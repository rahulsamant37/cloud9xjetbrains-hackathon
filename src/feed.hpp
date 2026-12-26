#pragma once
#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <nlohmann/json.hpp>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#include <zstd.h>

namespace scout {
using Json = nlohmann::json;
using std::string;
namespace fs = std::filesystem;
using std::vector;
inline void require(bool ok, const string &msg) {
    if (!ok)
        throw std::runtime_error(msg);
}

// Bound memory to the largest line and a pair of streaming buffers. No uncompressed file.
template <class Consumer> void lines(const fs::path &file, Consumer consume) {
    std::ifstream stream(file, std::ios::binary);
    require(stream.good(), "Cannot read " + file.string());
    std::unique_ptr<ZSTD_DStream, decltype(&ZSTD_freeDStream)> decoder(ZSTD_createDStream(),
                                                                       ZSTD_freeDStream);
    require(decoder && !ZSTD_isError(ZSTD_initDStream(decoder.get())), "Cannot start zstd");
    vector<char> in(ZSTD_DStreamInSize()), out(ZSTD_DStreamOutSize());
    string line;
    size_t remaining = 1;
    while (stream.read(in.data(), in.size()) || stream.gcount()) {
        ZSTD_inBuffer src{in.data(), size_t(stream.gcount()), 0};
        while (src.pos < src.size) {
            ZSTD_outBuffer dst{out.data(), out.size(), 0};
            remaining = ZSTD_decompressStream(decoder.get(), &dst, &src);
            require(!ZSTD_isError(remaining), "Invalid zstd stream " + file.string());
            const std::string_view block(out.data(), dst.pos);
            size_t first = 0;
            while (first < block.size()) {
                const size_t end = block.find('\n', first);
                line.append(block.substr(first, end - first));
                require(line.size() <= size_t{64} * 1024 * 1024, "Oversized GRID envelope");
                if (end == string::npos)
                    break;
                if (!line.empty())
                    consume(line);
                line.clear();
                first = end + 1;
            }
        }
    }
    require(!stream.bad() && !remaining, "Missing or truncated stream " + file.string());
    if (!line.empty())
        consume(line);
}

inline long long millis(const string &t) {
    const std::string_view v(t);
    require(v.size() >= 20 && v.back() == 'Z' && v[4] == '-' && v[7] == '-' && v[10] == 'T' &&
                v[13] == ':' && v[16] == ':' &&
                (v.size() == 20 || (v[19] == '.' && v.size() >= 22 && v.size() <= 30)),
            "Expected ISO 8601 UTC timestamp");
    auto number = [&](size_t start, size_t width) {
        int value = 0;
        const auto *first = v.data() + start;
        const auto [ptr, ec] = std::from_chars(first, first + width, value);
        require(ec == std::errc{} && ptr == first + width && *first != '-', "Invalid timestamp field");
        return value;
    };
    int y = number(0, 4), m = number(5, 2), d = number(8, 2), h = number(11, 2), mi = number(14, 2),
        s = number(17, 2);
    using namespace std::chrono;
    const year_month_day date{year(y), month(unsigned(m)), day(unsigned(d))};
    require(date.ok() && h >= 0 && h < 24 && mi >= 0 && mi < 60 && s >= 0 && s < 60, "Invalid UTC date");
    int frac = 0;
    if (t[19] == '.')
        for (size_t k = 20; k < t.size() - 1; ++k) {
            require(t[k] >= '0' && t[k] <= '9', "Invalid fraction");
            if (k < 23)
                frac += (t[k] - '0') * (k == 20 ? 100 : k == 21 ? 10 : 1);
        }
    return duration_cast<milliseconds>(sys_days(date).time_since_epoch()).count() +
           ((h * 60LL + mi) * 60 + s) * 1000 + frac;
}
struct Point {
    double x = 0, y = 0;
};
inline Point point(const Json &j) { return {j.at("x").get<double>() / 100, j.at("y").get<double>() / 100}; }
inline double distance(Point a, Point b) { return std::hypot(a.x - b.x, a.y - b.y); }
struct Player {
    string name, agent;
    bool home = false, op = false;
    Point pos;
};
struct Cast {
    string pid, ability;
    long long stamp = 0;
    Point pos, view;
};
struct Shot {
    string pid;
    Point pos;
};
struct Round {
    int number = 0;
    long long live = 0;
    bool attack = false, won = false, scored = false;
    std::map<string, Player> roster;
    vector<Cast> casts;
    vector<Shot> kills;
    char plant = '-';
    int seen = 0;
};
struct Game {
    string series, opp, patch, date;
    int number = 0;
    vector<Round> rounds;
};
struct Supplement {
    string gid;
    Cast cast;
};
inline bool hasOp(const Json &inventory) {
    for (const auto &item : inventory.at("items"))
        if (item.at("id") == "operator" && item.value("quantity", 0) > 0)
            return true;
    return false;
}
inline void freeze(Round &r, const Json &game, long long at, Game &match) {
    require(!r.live, "Duplicate barrier drop");
    r.live = at;
    for (const auto &team : game.at("teams")) {
        const bool home = team.at("name") == "Cloud9 GC";
        if (home)
            r.attack = team.at("side") == "attacker";
        else
            match.opp = team.at("name");
        for (const auto &p : team.at("players")) {
            Player x{p.at("name"), p.at("character").at("name"), home, hasOp(p.at("inventory")),
                     point(p.at("position"))};
            r.roster.emplace(p.at("id").get<string>(), x);
        }
    }
    require(r.roster.size() == 10 && std::count_if(r.roster.begin(), r.roster.end(),
                                                   [](const auto &e) { return e.second.home; }) == 5,
            "Expected Cloud9 GC and one opponent");
}

inline Game load(const fs::path &root, const string &id) {
    std::map<string, Supplement> supplements;
    lines(root / "val-ability-supplements" / (id + ".jsonl.zst"), [&](const string &line) {
        auto v = Json::parse(line);
        require(v.at("series_id") == id, "Supplement series mismatch");
        if (!v.at("in_grid").get<bool>() || v.at("quality") != "ok" || v.at("ability").is_null())
            return;
        const auto &ip = v.at("interpolated");
        const auto &aim = ip.at("view");
        Cast c{v.at("player_id"),
               v.at("ability"),
               millis(v.at("occurred_at")),
               point(ip.at("position")),
               {aim.at("x"), aim.at("y")}};
        require(
            supplements.emplace(v.at("grid_event_id").get<string>(), Supplement{v.at("game_id"), c}).second,
            "Duplicate supplement ID");
    });
    Game m;
    m.series = id;
    string gid;
    bool open = false, valid = false, finished = false;
    int sessions = 0, score = -1, wins = -1;
    std::set<string> used;
    // Skip only envelopes that cannot affect any measurement. Parse complete selected
    // envelopes so multi-event records and JSON nesting remain intact.
    lines(root / "val" / ("events_" + id + "_grid.jsonl.zst"), [&](const string &line) {
        if (!open && line.find("grid-started-feed") == string::npos &&
            line.find("game-started-round") == string::npos &&
            line.find("series-ended-game") == string::npos && line.find("ended-series") == string::npos &&
            line.find("-!") == string::npos)
            return;
        static constexpr const char *keys[] = {"grid-started-feed",
                                               "game-started-round",
                                               "round-ended-freezetime",
                                               "player-used-ability",
                                               "player-completed-plantBomb",
                                               "team-won-round",
                                               "game-ended-round",
                                               "series-ended-game",
                                               "player-killed-player",
                                               "ended-series",
                                               "!started-game",
                                               "!started-round",
                                               "!won-round",
                                               "!ended-round",
                                               "!used-ability",
                                               "!killed-player",
                                               "!completed-plantBomb",
                                               "!ended-freezetime"};
        if (std::none_of(std::begin(keys), std::end(keys),
                         [&](auto k) { return line.find(k) != string::npos; }))
            return;
        const Json env = Json::parse(line);
        require(env.at("seriesId") == id, "Feed series mismatch");
        const string t = env.at("occurredAt");
        for (const Json &e : env.at("events")) {
            const string type = e.at("type");
            if (type == "grid-started-feed")
                require(++sessions == 1, "Multiple sessions unsupported");
            if (e.value("includesFullState", false) && e.contains("seriesState")) {
                const auto &state = e.at("seriesState");
                valid = state.value("valid", false);
                finished = state.value("finished", false);
            }
            if ((open || (!gid.empty() && e.contains("target") && e.at("target").at("id") == gid)) &&
                type.find("-!") != string::npos && type != "player-!purchased-item")
                throw std::runtime_error("Review rollback before analysis: " + type);
            if (type == "game-started-round") {
                require(!open, "Round boundary missing");
                const auto &g = e.at("seriesState").at("games").back();
                if (g.at("map").at("name") != "lotus")
                    continue;
                if (gid.empty()) {
                    gid = g.at("id");
                    m.patch = g.at("titleVersion").at("name");
                    m.number = g.at("sequenceNumber");
                    m.date = t.substr(0, 10);
                }
                require(g.at("id") == gid, "Multiple Lotus maps in series");
                open = true;
                auto &r = m.rounds.emplace_back();
                r.number = g.at("segments").back().at("sequenceNumber");
                require(r.number == int(m.rounds.size()), "Round number gap");
            }
            if (type == "series-ended-game" && !gid.empty()) {
                for (const auto &g : e.at("seriesState").at("games"))
                    if (g.at("id") == gid && g.at("finished") == true) {
                        score = 0;
                        for (const auto &team : g.at("teams")) {
                            score += team.at("score").get<int>();
                            if (team.at("name") == "Cloud9 GC")
                                wins = team.at("score");
                        }
                    }
            }
            if (!open)
                continue;
            Round &r = m.rounds.back();
            if (type == "round-ended-freezetime") {
                const auto &g = e.at("seriesState").at("games").back();
                require(g.at("id") == gid, "Wrong game at barrier drop");
                freeze(r, g, millis(t), m);
            } else if (type == "player-used-ability") {
                ++r.seen;
                const string eid = e.at("id");
                require(used.insert(eid).second, "Duplicate cast");
                auto it = supplements.find(eid);
                if (it == supplements.end())
                    continue;
                const auto &[game, c] = it->second;
                require(game == gid && e.at("actor").at("id") == c.pid && c.stamp == millis(t) &&
                            e.at("target").at("id") == c.ability,
                        "Supplement join failed");
                r.casts.push_back(c);
            } else if (type == "player-completed-plantBomb") {
                const auto xy = point(e.at("actor").at("state").at("game").at("position"));
                r.plant = xy.y > 25 ? 'A' : xy.y < -20 ? 'C' : 'B';
            } else if (type == "player-killed-player") {
                const auto &actor = e.at("actor");
                const auto &delta = actor.at("stateDelta").at("game");
                if (delta.contains("weaponKills") && delta.at("weaponKills").value("operator", 0) > 0)
                    r.kills.push_back({actor.at("id"), point(actor.at("state").at("game").at("position"))});
            } else if (type == "team-won-round") {
                require(!r.scored, "Duplicate winner");
                r.won = e.at("actor").at("state").at("name") == "Cloud9 GC";
                r.scored = true;
            } else if (type == "game-ended-round") {
                require(r.live && r.scored, "Incomplete round");
                for (auto &c : r.casts)
                    require(r.roster.contains(c.pid), "Unknown caster");
                open = false;
            }
        }
    });
    require(valid && finished && sessions == 1 && !open && !m.rounds.empty(),
            "Invalid, incomplete or missing Lotus match " + id);
    require(score == int(m.rounds.size()) &&
                wins == std::count_if(m.rounds.begin(), m.rounds.end(), [](auto &r) { return r.won; }),
            "Final score mismatch");
    return m;
}
} // namespace scout
