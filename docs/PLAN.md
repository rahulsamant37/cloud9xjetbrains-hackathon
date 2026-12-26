# Hackathon Plan — Cloud9 x JetBrains 2026

**Time remaining:** ~19 days (Deadline: **Jan 13, 2027 @ 12:30am GMT+5:30**)

---

## 1. Which Category Fits You Best?

Based on your **C++ / competitive programming / CLion** workflow:

| Category | Fit for C++ / CLion | Why |
| :--- | :--- | :--- |
| **Category 1 (VAL/GC): Tactical Scouting (Utility & Operator Profiler)** | **Best Fit (Recommended)** | Heavily **spatial & algorithmic**: 2D map coordinates, clustering/heatmaps, timing distributions, angle/position tendencies, and fast batch parsing of GRID match files. C++20 in CLion is genuinely justified here—you just pair it with a crisp visual map output (HTML/SVG report or lightweight native viewer) so coaches can actually use it. |
| **Category 2 (LoL): Macro Scouting & Draft System** | Moderate Fit | *Fearless Draft Organizer* is mostly web CRUD/UI (better suited to WebStorm/React). *Macro Scouting* has algorithmic value (pathing/timings), but judges evaluate LoL coaching workflows heavily on familiar web dashboard UX. |
| **Category 3 (Event Mini Game)** | Strong Backup | CLion + C++ + Raylib/SFML is great for snappy 60fps games. Downside: art/audio/polish takes significant solo time, and you compete directly against Unity/Godot/Rider teams. |

**Recommendation:** Go with **Category 1 (VAL/GC)** and pick **one** crisp blueprint to execute deeply instead of trying to do everything:
- **Option A — Operator Tendency & Sniper Profiler:** For a given opponent team/player and map, compute preferred Operator hold/peek zones, first-contact timing windows, post-shot reposition frequency, round-economy correlation (when they force vs. save OP), and counter-utility recommendations.
- **Option B — Utility Placement & Ability Analysis Engine:** Cluster smoke/flash/recon placements across rounds by side and timing, detect repeatable set plays (default vs. execute utility), and flag under-used/predictable zones coaches can punish.

*(Bonus edge: building a **dual-view core** where the C++ engine computes spatial clusters + timing stats for both utility AND Operator events lets you keep the architecture clean and pick the strongest headline story once you inspect the real GRID schema.)*

---

## 2. Recommended Architecture (Simple, Fast, Judge-Friendly)

```text
GRID Match JSON/CSV (data/raw/)
        │
        ▼
  C++20 Core Engine (built in CLion)
  ├── parser/       Parse matches, rounds, players, positions, abilities, weapons
  ├── analytics/    Spatial clustering, KDE/grid heatmaps, timing buckets, tendencies
  └── export/       Write clean JSON + self-contained interactive HTML scouting report
        │
        ▼
  Coach-Ready Output (open report/index.html in browser OR host via GitHub Pages)
```

Why this architecture wins on a 19-day solo timeline:
- **Zero painful C++ GUI yak-shaving** (unless you later want Raylib/ImGui).
- **100% reproducible & judge-accessible**: judges can either run the binary locally OR open a live deployed static report URL with real pre-computed results.
- **Plays directly to C++ + CLion**: fast batch ingestion, clean data structures, unit tests with CTest, profiling/sanitizers in CLion.

---

## 3. 19-Day Roadmap

### Phase 1 — Setup & Data (Dec 25 – Dec 28)
- [ ] Register on Devpost, claim JetBrains trial code (if needed), join Cloud9 Discord.
- [ ] Download official **GRID** VALORANT / Game Changers data into `data/raw/`.
- [ ] Read the **Submission Specifics** tab for Category 1 exact required outputs.
- [ ] Open this repo in CLion, verify CMake builds cleanly, and commit `.idea/`.
- [ ] Inspect the actual GRID JSON/CSV schema and finalize Option A vs. Option B.

### Phase 2 — C++20 Engine Core (Dec 29 – Jan 3)
- [ ] Add a minimal JSON parser (e.g., `nlohmann/json` single-header or CMake `FetchContent`).
- [ ] Implement match/round/event data model and GRID parser in `src/parser/`.
- [ ] Write unit tests (CTest) against `data/sample/` fixtures.
- [ ] Build core analytics:
  - Spatial grid heatmap / clustering for map coordinates
  - Round phase timing buckets (early / mid / late / post-plant)
  - Player/team tendency aggregations (by map, side, economy, agent)

### Phase 3 — Coach-Ready Visual Output (Jan 4 – Jan 8)
- [ ] Build `export/` module outputting a clean JSON summary + self-contained interactive HTML map viewer (canvas/SVG overlay, filter by team/player/map/side/round phase).
- [ ] Add actionable coaching insights ("Top 3 Predictable Habits", "Suggested Counter-Executes").
- [ ] Test on multiple maps/matches from GRID data.
- [ ] Save 1–2 polished screenshots and log any Junie/Air/CLion workflows in `docs/AI_WORKFLOW_STORY.md`.

### Phase 4 — Polish & Submit (Jan 9 – Jan 12)
- [ ] Clean up `README.md` with exact build/run steps, screenshots, and JetBrains tool breakdown.
- [ ] Finalize `docs/METHODOLOGY.md` and `docs/AI_WORKFLOW_STORY.md`.
- [ ] Verify a fresh clone builds cleanly and `.idea/` (plus `.junie/` / `.air/`) is committed.
- [ ] Record & upload ≤ 3-minute public YouTube demo video.
- [ ] Submit on Devpost **before Jan 13, 2027 @ 12:30am GMT+5:30** (aim for at least 6–12 hours early).

---

## 4. Using CLion + JetBrains Air / Junie Well
- Keep `.idea/` (excluding `workspace.xml` and caches), `.junie/`, and `.air/` committed—the hackathon explicitly encourages it.
- Use CLion's **CMake**, **Debugger**, **Clang-Tidy**, and **Profiler / Sanitizers** while developing, and note real examples (e.g., bugs caught, refactors, perf gains) in `docs/AI_WORKFLOW_STORY.md` to compete for the **$1,000 Bonus Prize**.
