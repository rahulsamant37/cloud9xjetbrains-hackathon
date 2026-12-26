#include "analysis.hpp"
#include <cstdlib>
#include <future>
#include <iostream>
using namespace scout;
namespace {
void save(const fs::path &path, const string &data) {
    std::ofstream out(path, std::ios::binary);
    out << data;
    out.close();
    require(bool(out), "Write failed: " + path.string());
}
void audit(const vector<Game> &games, const fs::path &dir) {
    std::ofstream out(dir / "rounds.tsv");
    out << "series\tmap_number\tround\tC9_side\tplant_site\tC9_result\taccepted\ttotal\tsetup_keys\n";
    for (const auto &g : games)
        for (const auto &r : g.rounds) {
            out << g.series << '\t' << g.number << '\t' << r.number << '\t'
                << (r.attack ? "attack" : "defense") << '\t' << r.plant << '\t' << (r.won ? "W" : "L")
                << '\t' << r.casts.size() << '\t' << r.seen << '\t';
            std::set<string> keys;
            for (auto &c : r.casts) {
                auto k = keyFor(r.roster.at(c.pid), r, c);
                keys.insert(k.name + "/" + k.agent + "/" + k.ability + "/" + std::to_string(k.window) +
                            "/" + string(zones[nearest(c.pos)].name));
            }
            for (auto &k : keys)
                out << k << " | ";
            out << '\n';
        }
    out.close();
    require(bool(out), "Audit write failed");
}
} // namespace
int main(int argc, char **argv) try {
    const auto env = std::getenv("STL_DATA_DIR");
    fs::path root = env ? env : "../stl-hackathon-2026-grid-starter";
    fs::path dest = "out", source = SCOUT_TEMPLATE;
    bool local = false;
    vector<string> ids = {"2972904", "2972913", "2972924", "2972926", "2972936"};
    for (int i = 1; i < argc; ++i) {
        const string arg = argv[i];
        if (arg == "--help") {
            std::cout << "Crossread | C++20 Lotus scout\n--data DIR  --out DIR  --template FILE  --audit "
                         "(private local TSV)\n";
            return 0;
        }
        if (arg == "--audit") {
            local = true;
            continue;
        }
        require(i + 1 < argc, "Missing option value");
        if (arg == "--data")
            root = argv[++i];
        else if (arg == "--out")
            dest = argv[++i];
        else if (arg == "--template")
            source = argv[++i];
        else
            throw std::runtime_error("Unknown option " + arg);
    }
    vector<std::future<Game>> jobs;
    jobs.reserve(ids.size());
    for (auto &id : ids)
        jobs.push_back(std::async(std::launch::async, load, root, id));
    vector<Game> games;
    games.reserve(ids.size());
    for (auto &job : jobs) {
        Game g = job.get();
        require(games.empty() || g.date > games.back().date,
                "Expected distinct dates in chronological order");
        require(g.patch == (games.size() + 1 == ids.size() ? "13.05" : "13.02"), "Unexpected patch");
        std::cout << g.date << " vs " << g.opp << ": " << g.rounds.size() << " rounds\n";
        games.push_back(std::move(g));
    }
    const Json data = summarize(games);
    std::ifstream in(source, std::ios::binary);
    string html((std::istreambuf_iterator<char>(in)), {});
    const string tag = R"(<script type="application/json" id="scout-data">)";
    auto a = html.find(tag);
    require(a != string::npos, "Missing report template");
    a += tag.size();
    const auto b = html.find("</script>", a);
    require(b != string::npos, "Invalid report template");
    string payload = data.dump();
    for (size_t pos = 0; (pos = payload.find('<', pos)) != string::npos; pos += 6)
        payload.replace(pos, 1, "\\u003c");
    html.replace(a, b - a, payload);
    fs::create_directories(dest);
    save(dest / "index.html", html);
    save(dest / "summary.json", data.dump(2) + "\n");
    if (local)
        audit(games, dest);
    std::cout << data.at("signals").size() << " profiles. Open " << dest / "index.html" << '\n';
    return 0;
} catch (const std::exception &e) {
    std::cerr << "Crossread: " << e.what() << '\n';
    return 1;
}
