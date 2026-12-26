#pragma once
#include "feed.hpp"
#include <numbers>
#include <tuple>

namespace scout {
// Rounded landmark centres in metres. Display orientation is (y, -x).
struct Landmark {
    std::string_view name;
    Point center;
};
inline constexpr std::array<Landmark, 27> zones = {
    {{"A Top", {93, 50}},     {"A Drop", {95, 61}},         {"A Site", {77, 56}},
     {"A Tree", {61, 56}},    {"A Door", {56, 52}},         {"A Main", {53, 42}},
     {"A Rubble", {44, 49}},  {"A Root", {44, 33}},         {"A Lobby", {27, 29}},
     {"C Lobby", {14, -16}},  {"B Pillars", {36, 7}},       {"B Main", {49, 0}},
     {"C Door", {48, -18}},   {"B Site", {64, 7}},          {"A Link", {60, 21}},
     {"B Upper", {77, 15}},   {"C Waterfall", {67, -20}},   {"C Link", {75, -14}},
     {"A Stairs", {83, 39}},  {"C Mound", {39, -16}},       {"C Main", {53, -31}},
     {"C Bend", {57, -53}},   {"C Site", {67, -43}},        {"C Hall", {79, -43}},
     {"C Gravel", {89, -18}}, {"Defender Spawn", {97, 17}}, {"Attacker Spawn", {14, 8}}}};
inline int nearest(Point p) {
    auto it = std::min_element(zones.begin(), zones.end(), [&](auto &a, auto &b) {
        return distance(a.center, p) < distance(b.center, p);
    });
    return int(it - zones.begin());
}
inline int phase(long long dt) { return dt < 0 ? 0 : dt < 15000 ? 1 : dt < 40000 ? 2 : 3; }
struct Outcome {
    std::array<int, 4> plants{};
    int wins = 0;
    void add(const Round &r, bool home) {
        ++plants.at(string("ABC-").find(r.plant));
        wins += r.won == home;
    }
    Json json() const { return {{"plants", plants}, {"wins", wins}}; }
};
struct Spot {
    vector<int> hits;
    Outcome baseline, check;
    vector<double> times;
    Point sum;
    int aims = 0;
    void record(const Round &r, const Cast &c, bool home, size_t i, size_t size) {
        hits.resize(size);
        ++hits[i];
        if (i + 1 == size) {
            check.add(r, home);
            return;
        }
        baseline.add(r, home);
        times.push_back(double(c.stamp - r.live) / 1000);
        const double len = std::hypot(c.view.x, c.view.y);
        if (len > 0.05) {
            sum.x += c.view.y / len;
            sum.y -= c.view.x / len;
            ++aims;
        }
    }
    Json json(int z) const {
        Json j = {{"z", z}, {"hits", hits}, {"base", baseline.json()}, {"test", check.json()}};
        auto sorted = times;
        std::sort(sorted.begin(), sorted.end());
        if (sorted.size() >= 3) {
            size_t n = sorted.size();
            j["median"] = std::round((sorted[(n - 1) / 2] + sorted[n / 2]) / 2);
            if (aims >= 3) {
                j["direction"] = std::round(std::atan2(sum.y, sum.x) * 12 / std::numbers::pi) * 15;
                j["focus"] = std::round(100 * std::hypot(sum.x, sum.y) / aims);
            }
        }
        return j;
    }
};
// In the pooled opponent view the unit is agent, regardless of who piloted it.
struct Key {
    bool home, attack;
    string agent, name, ability;
    int window;
    auto operator<=>(const Key &) const = default;
};
inline Key keyFor(const Player &p, const Round &r, const Cast &c) {
    return {p.home,    r.attack == p.home,     p.agent, p.home ? p.name : "Opponents",
            c.ability, phase(c.stamp - r.live)};
}
inline Json signals(const vector<Game> &games) {
    std::set<Key> keys;
    for (size_t i = 0; i + 1 < games.size(); ++i)
        for (auto &r : games[i].rounds)
            for (auto &c : r.casts)
                keys.insert(keyFor(r.roster.at(c.pid), r, c));
    Json results = Json::array();
    for (const auto &k : keys) {
        vector<int> eligible(games.size()), any(games.size());
        std::map<int, Spot> spots;
        Outcome base, test;
        for (size_t i = 0; i < games.size(); ++i)
            for (const Round &r : games[i].rounds) {
                if ((r.attack == k.home) != k.attack)
                    continue;
                const auto has = [&](const auto &entry) {
                    const auto &p = entry.second;
                    return p.home == k.home && p.agent == k.agent && (!k.home || p.name == k.name);
                };
                if (std::none_of(r.roster.begin(), r.roster.end(), has))
                    continue;
                ++eligible[i];
                (i + 1 == games.size() ? test : base).add(r, k.home);
                // A recast in the same region can never inflate round prevalence.
                std::set<int> visited;
                for (auto &c : r.casts) {
                    const auto &p = r.roster.at(c.pid);
                    if (keyFor(p, r, c) != k)
                        continue;
                    const int z = nearest(c.pos);
                    if (visited.insert(z).second)
                        spots[z].record(r, c, k.home, i, games.size());
                }
                if (!visited.empty())
                    ++any[i];
            }
        Json list = Json::array();
        for (auto &[z, s] : spots) {
            if (s.times.size() >= 3 &&
                std::count_if(s.hits.begin(), s.hits.end() - 1, [](int x) { return x > 0; }) >= 2)
                list.push_back(s.json(z));
        }
        if (!list.empty())
            results.push_back({{"home", k.home},
                               {"attack", k.attack},
                               {"agent", k.agent},
                               {"name", k.name},
                               {"ability", k.ability},
                               {"phase", k.window},
                               {"eligible", eligible},
                               {"any", any},
                               {"base", base.json()},
                               {"test", test.json()},
                               {"spots", list}});
    }
    return results;
}
inline Json operatorBrief(const vector<Game> &games, bool home, bool attack) {
    int n = 0, holds = 0, won = 0, frags = 0;
    std::map<int, int> positions, contacts;
    std::map<string, int> carriers;
    vector<int> usage;
    for (auto &game : games) {
        usage.push_back(0);
        for (auto &r : game.rounds) {
            if ((r.attack == home) != attack)
                continue;
            ++n;
            bool held = false;
            for (const auto &[id, p] : r.roster)
                if (p.home == home && p.op) {
                    held = true;
                    ++positions[nearest(p.pos)];
                    ++carriers[p.name];
                }
            if (held) {
                ++holds;
                ++usage.back();
                won += r.won == home;
            }
            for (auto &s : r.kills)
                if (r.roster.at(s.pid).home == home) {
                    ++frags;
                    ++contacts[nearest(s.pos)];
                }
        }
    }
    return {{"home", home},         {"attack", attack},    {"rounds", n},    {"holds", holds},
            {"wins", won},          {"frags", frags},      {"usage", usage}, {"positions", positions},
            {"contacts", contacts}, {"carriers", carriers}};
}
inline Json summarize(const vector<Game> &games) {
    require(games.size() >= 3, "At least two discovery matches and a later test required");
    Json result = {{"signals", signals(games)},
                   {"ops", Json::array()},
                   {"games", Json::array()},
                   {"zones", Json::array()}};
    for (auto &z : zones)
        result["zones"].push_back({z.name, z.center.x, z.center.y});
    for (auto &g : games) {
        int used = 0, seen = 0, att = 0;
        for (auto &r : g.rounds) {
            used += int(r.casts.size());
            seen += r.seen;
            att += r.attack;
        }
        result["games"].push_back({{"opponent", g.opp},
                                   {"date", g.date},
                                   {"patch", g.patch},
                                   {"rounds", g.rounds.size()},
                                   {"att", att},
                                   {"used", used},
                                   {"seen", seen}});
    }
    for (bool team : {true, false})
        for (bool attack : {true, false})
            result["ops"].push_back(operatorBrief(games, team, attack));
    require(!result["signals"].empty(), "Insufficient repeated setups");
    return result;
}
} // namespace scout
