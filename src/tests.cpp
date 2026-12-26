#include "analysis.hpp"
#include <iostream>
using namespace scout;
namespace {
int checks = 0;
void check(bool b, const string &what) {
    ++checks;
    require(b, what);
}
template <class F> void rejects(F f, const string &msg) {
    try {
        f();
    } catch (const std::exception &) {
        ++checks;
        return;
    }
    throw std::runtime_error(msg);
}
void streamTest() {
    const auto path =
        fs::temp_directory_path() /
        ("crossread-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) +
         ".zst");
    const string input = string(400000, 'X') + "\n\nlast";
    string compressed(ZSTD_compressBound(input.size()), ' ');
    const auto size = ZSTD_compress(compressed.data(), compressed.size(), input.data(), input.size(), 3);
    require(!ZSTD_isError(size), "test compression failed");
    std::ofstream(path, std::ios::binary).write(compressed.data(), size);
    vector<string> result;
    lines(path, [&](auto &line) { result.push_back(line); });
    check(result.size() == 2 && result[0].size() == 400000 && result[1] == "last",
          "chunk boundaries or last line");
    fs::resize_file(path, size - 1);
    rejects([&] { lines(path, [](auto &) {}); }, "truncated input accepted");
    fs::remove(path);
}
void scoutingTest() {
    vector<Game> games(3);
    for (auto &g : games)
        for (int i = 0; i < 4; ++i) {
            Round &r = g.rounds.emplace_back();
            r.live = 10000;
            r.attack = true;
            r.won = true;
            r.plant = 'C';
            r.roster["1"] = {"Pilot", "fade", true, true, {14, -16}};
            r.roster["2"] = {"Other", "viper", false, false, {10, -4}};
            if (i < 2) {
                Cast c{"1", "haunt", 10123, {14, -16}, {1, 0}};
                r.casts = {c, c};
                r.kills.push_back({"1", {53, -31}});
            }
        }
    games[0].rounds[2].roster["1"].agent = "neon";
    games[2].rounds[0].casts[0].ability = "test-only";
    games[2].rounds[0].casts[1].ability = "test-only";
    auto j = signals(games);
    check(j.size() == 1, "held-out feature leakage");
    const auto &a = j[0];
    const auto &z = a["spots"][0];
    check(a["eligible"] == Json::array({3, 4, 4}), "agent denominator");
    check(z["hits"] == Json::array({2, 2, 1}), "duplicate cast handling");
    check(z["base"]["plants"] == Json::array({0, 0, 4, 0}), "plant outcome");
    check(z["test"]["wins"] == 1, "holdout isolation");
    check(z["direction"] == -90 && z["focus"] == 100, "view rotation");
    check(operatorBrief(games, true, true)["holds"] == 12, "inventory");
    check(operatorBrief(games, true, true)["frags"] == 6, "weapon kills");
    check(operatorBrief(games, false, false)["rounds"] == 12, "side inversion");
    games[1].rounds.clear();
    check(signals(games).empty(), "single-match cue leaked");
}
} // namespace
int main() try {
    check(millis("2026-09-03T00:00:00.1Z") - millis("2026-09-02T23:59:59.999Z") == 101, "midnight");
    check(phase(-1) == 0 && phase(0) == 1 && phase(14999) == 1 && phase(15000) == 2 && phase(40000) == 3,
          "time boundaries");
    check(zones[nearest({14.1, -15.7})].name == "C Lobby", "map orientation");
    check(!hasOp(Json::parse(R"({"items":[{"id":"operator","quantity":0}]})")), "zero quantity");
    rejects([] { millis("2026-13-10T20:12:02Z"); }, "month overflow");
    rejects([] { millis("2026-02-30T20:12:02Z"); }, "impossible date");
    rejects([] { millis("2026-10-02T20:12:xxZ"); }, "non-number");
    rejects([] { millis("2026-10-02T20:12:02.334qZ"); }, "fraction suffix");
    streamTest();
    scoutingTest();
    std::cout << checks << " checks passed\n";
    return 0;
} catch (std::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
}
