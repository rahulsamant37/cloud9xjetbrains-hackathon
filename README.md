# Cloud9 x JetBrains: Sky's The Limit Hackathon 2026

> **Category:** Category 1 (VAL/GC) — VALORANT Tactical Scouting, Utility Placement & Operator Profiler *(subject to final lock-in)*
> **Deadline:** Jan 13, 2027 @ 12:30am GMT+5:30
> **License:** [MIT](LICENSE)

## Overview
A high-performance C++20 tactical scouting and analytics engine built in **JetBrains CLion** for Cloud9 VALORANT and Game Changers coaching workflows.

*(Update this section with your final feature list, screenshots, and live demo link before submission.)*

## JetBrains Tools Used
- **CLion** — Primary C++20 / CMake IDE for building, debugging, profiling, and refactoring the scouting engine.
- **JetBrains Air / Junie** — *(Document exact workflows used during the build; keep `.idea/`, `.junie/`, and `.air/` committed as supporting evidence.)*

## Quick Start (CLI)
```bash
cmake -S . -B build -G Ninja
cmake --build build
./build/val_tactical_scout
```

## Opening in CLion
1. Launch CLion (`clion /home/rahul/github/cloud9xjetbrains-hackathon`).
2. Select **Open** and choose the repository root containing `CMakeLists.txt`.
3. CLion will auto-detect `CMakeLists.txt`, generate `.idea/`, and configure the C++20 build profile.
4. Click **Run** on the `val_tactical_scout` target.

## Repository Layout
```text
.
├── CMakeLists.txt
├── LICENSE
├── README.md
├── .gitignore
├── include/scout/          # Public C++20 headers
├── src/                    # Engine implementation
├── data/
│   ├── raw/                # Official GRID data (gitignored)
│   └── sample/             # Small fixture data for reproducible runs
└── docs/
    ├── PLAN.md             # Category comparison & 19-day roadmap
    ├── METHODOLOGY.md      # Required submission methodology write-up
    └── AI_WORKFLOW_STORY.md # Optional $1,000 bonus prize write-up
```

## Submission Checklist
- [ ] Public repository with MIT `LICENSE` at root
- [ ] `.idea/` (and `.junie/` / `.air/` if used) committed as supporting evidence
- [ ] Working demo link or judge-accessible build with clear install instructions
- [ ] Text description detailing features & JetBrains tools used
- [ ] Completed [docs/METHODOLOGY.md](docs/METHODOLOGY.md)
- [ ] Demo video (≤ 3 minutes, public on YouTube)
- [ ] Selected category on Devpost
- [ ] *(Optional Bonus Prize)* Completed [docs/AI_WORKFLOW_STORY.md](docs/AI_WORKFLOW_STORY.md) or short demo video
