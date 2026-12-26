# Crossread

**Does an opening give away the finish?** A C++20 scouting report for Cloud9 Game Changers on Lotus. Built for Category 1 of Sky’s The Limit 2026.

**Try it offline.** Download this repository as a ZIP, extract it and open [index.html](index.html) in a modern browser. The report includes its styles, interactions and aggregate results. It needs no account, server, build step or internet connection. GitHub's file viewer only displays the source.

![Crossread on Lotus with a Fade Haunt selected and the C plant comparison](docs/overview.png)

## A two-minute coach walkthrough

1. Start on **Utility → Cloud9 GC → Attack → Swiss**. In the first 15 seconds, leelee cast Fade’s Haunt near C Lobby in **23 of 44** attack rounds.
2. Choose **Plants**. C was the finish in **14/23 (61%)** of those rounds and **3/21 (14%)** of the other rounds. Rounds without a plant count too. The roughly 47 percentage point gap makes this a good scrim experiment.
3. Open **Evidence**. The later playoff map has just three matching rounds. C followed in two. Test the same opener with an A finish and have a coach record whether defenders leave A early. Verify on film that the opponents can recognize the cue.
4. Try **Defense → Buy phase → Razorvine → A Stairs**. That origin went from **19/39** rounds to **0/12** in the playoff. An old heatmap alone would miss the change.
5. In **Operator**, switch from **Barrier drop** to **Kills**. Compare who started with the weapon and where the shooter secured eliminations. Add observations to **Prep sheet**, type practice notes and export or print them. Export before moving between devices or clearing local storage.

This is historical analysis on a deliberately narrow five-map sample. No live client integration. Markers indicate approximate **caster** locations. The map is an original schematic, and the connectors show associations between origins and outcomes.

## Rebuild the analysis

For a fresh Linux build use GCC 12+ or a comparable C++20 compiler, CMake 3.21+, Ninja, zstd and nlohmann/json 3.11+. The system packages on Debian 12 or newer are sufficient.

```sh
sudo apt-get install build-essential cmake ninja-build libzstd-dev nlohmann-json3-dev
cmake --preset release
cmake --build --preset release
ctest --preset release
```

The tests use synthetic inputs. To recompute the five maps during the licensed hackathon period, eligible participants can obtain the [official starter](https://github.com/cloud9esports/stl-hackathon-2026-grid-starter) **outside** this checkout under its [data license](https://github.com/cloud9esports/stl-hackathon-2026-grid-starter/blob/main/LICENSE.md).

```sh
git clone --depth 1 --filter=blob:none --sparse https://github.com/cloud9esports/stl-hackathon-2026-grid-starter.git ../stl-hackathon-2026-grid-starter
git -C ../stl-hackathon-2026-grid-starter sparse-checkout set val val-ability-supplements
./build/release/val_tactical_scout --data ../stl-hackathon-2026-grid-starter --out out --audit
```

Expect **103 rounds**, **3,280 accepted casts** and **103 profiles**. Open `out/index.html`. The optional `--audit` flag also produces a private `out/rounds.tsv`. Open **Evidence → Choose file** to load it for a round-by-round VOD queue. The browser checks the log against every setup and keeps it in memory only. Never commit that log, raw feeds or extracts. The aggregate JSON in `out/summary.json` is for local validation.

The executable also accepts the data root via `STL_DATA_DIR`. Use `--template FILE` to locate the HTML if the original build directory has moved. The generator replaces only the embedded report data.

## Development and testing

Open the repository as a CMake project in CLion. Select the release preset and run `scout_tests` without data. For a real run, set the working directory of `val_tactical_scout` to the repository root and use the arguments above. The checked preset enables AddressSanitizer and UndefinedBehaviorSanitizer on GCC or Clang. See the [tooling record](docs/AI_WORKFLOW_STORY.md) for what was actually run.

Optional offline UI tests after installing Playwright and Chromium use the checked-in report. Append the local audit file as the second argument to exercise the queue too.

```sh
python3 -m pip install playwright
python3 -m playwright install chromium
python3 src/test_ui.py index.html
```

[Methodology and limitations](docs/METHODOLOGY.md) · [Data handling](data/README.md) · [Submission notes](docs/PLAN.md)

The [MIT license](LICENSE) covers original project code. The organizers retain their rights to match data. Team, game and tool names identify the subject of this independent analysis. No affiliation or endorsement is implied.
