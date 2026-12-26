# Crossread — JetBrains tooling and AI workflow

**Cloud9 × JetBrains: Sky's the Limit Hackathon**  
**Project:** Crossread — VALORANT Tactical Intelligence

## What we are building

Crossread turns GRID VALORANT match events into an interactive tactical scouting dashboard. Its C++20 processing engine analyses 103 rounds across five Cloud9 maps, exposing utility origins, plant-site tendencies, Operator positioning and evidence for coaching preparation.

For a tactical analyst, a timestamp error is not merely a software bug: it can place a utility cast in the wrong phase and distort the interpretation of a round. Our tooling workflow therefore prioritises correctness, reproducibility and transparent evidence over generating as much code as possible.

## JetBrains tooling in the verified workflow

The project was built and examined with command-line components distributed with **JetBrains CLion 2026.3.2.1 (CL-263.9005.122)** on Linux.

| Tool | Contribution |
| --- | --- |
| CLion-bundled CMake | Configured the C++20 project and generated its compilation database. |
| CLion-bundled Ninja | Built the scouting application and regression-test executable. |
| CLion-bundled CTest | Executed the unit and missing-input tests. |
| CLion-bundled Clang-Tidy | Identified fragile numeric parsing and opportunities for code improvements. |
| OpenAI ChatGPT and Codex | Assisted with architecture, implementation, debugging, testing, dashboard development and documentation. |

The graphical CLion IDE could not launch in the build environment. The verified record describes the bundled command-line tools, not an interactive IDE session. JetBrains Air and Junie have not yet been verified as used in this project.

## Case study: preventing a fragile clock from corrupting a tactical read

### 1. Identify the weakness

A cast occurring one millisecond before barriers drop belongs to setup. A cast at the drop belongs to the opening phase. The original reader used formatted scanning to convert timestamps into numeric values. Clang-Tidy identified an unchecked conversion risk.

### 2. Improve the implementation

The revised event reader:

- Uses `std::from_chars` with complete-field validation.
- Checks timestamp separators and valid calendar dates.
- Validates fractional seconds and handles midnight transitions.
- Uses a constant landmark table and reserves job storage.

### 3. Test the result

Regression tests cover malformed numeric fields, impossible calendar dates, invalid fractional suffixes and midnight rollover. Boundary tests cover casts at −1, 0, 14,999, 15,000 and 40,000 milliseconds.

The CLion-bundled build and CTest run passed both registered tests:

| Test | Result |
| --- | --- |
| `scout_unit` | PASS |
| `missing_input` | PASS (expected failure handled correctly) |

The selected Clang-Tidy checks reported no remaining project diagnostics after the fixes; third-party and explicitly suppressed diagnostics were excluded. Separate sanitizer checks passed with leak detection disabled in the traced environment. Browser automation also validated 788 utility views and six viewport widths offline.

## Why this workflow matters

Crossread is designed to let coaches inspect the evidence behind every tactical read. Automated tests and static analysis reduce the chance that an ingestion error becomes an apparently convincing coaching recommendation. The dashboard presents observed patterns rather than claiming causation, with appropriate caveats for small samples.

## Reproduce the verified build

On Linux, install GCC, libzstd development headers and nlohmann/json. Set `CLION_HOME` to the root of your CLion installation, then run from the repository root:

```sh
export PATH="$CLION_HOME/plugins/cmake/bin/cmake/linux/x64/bin:$CLION_HOME/bin/ninja/linux/x64:$PATH"
cmake -S . -B build/clion -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/clion
ctest --test-dir build/clion --output-on-failure
"$CLION_HOME/bin/clang/linux/x64/bin/clang-tidy" -p build/clion \
  --extra-arg="-isystem$(g++ -print-file-name=include)" \
  --header-filter='.*/src/(feed|analysis).hpp' \
  --checks='-*,bugprone-*,performance-*,modernize-use-override,readability-misleading-indentation,-bugprone-easily-swappable-parameters,-bugprone-exception-escape,-bugprone-narrowing-conversions' \
  src/main.cpp src/tests.cpp
```

The generated dashboard can be inspected by opening the repository's `index.html`.

## JetBrains Air and Junie — planned extension

The following is a proposed hands-on workflow, not a record of completed work:

1. Open Crossread in CLion and configure its CMake profile.
2. Ask Junie to add a CSV export of the currently selected tactical insights, preserving existing filters and avoiding raw GRID data exports.
3. Use Air to orchestrate review of the change, including empty selections, quoting, regression tests and offline operation.
4. Inspect the diff, build the project and run the relevant tests.
5. Commit the verified improvement and record the commit link, actual tool actions, test outcomes and screenshots here.

Suggested task prompt:

> Add a CSV export for the aggregate insights currently visible in Crossread. Preserve the active team and phase filters. Escape CSV fields correctly, export only aggregate data, cover empty selections and test the output. Do not introduce a server or network dependency. Explain the changes and how to reproduce the tests.

Before submitting this document for the bonus prize, replace this planned section with an account of the actual CLion, Air and Junie workflow. Do not describe these steps as completed until they have been performed.

## Further evidence

- [Source repository](https://github.com/rahulsamant37/cloud9xjetbrains-hackathon)
- [Detailed methodology](docs/METHODOLOGY.md)
- [Verified tooling record](docs/AI_WORKFLOW_STORY.md)
- [Project README](README.md)

No raw GRID match feeds are included in this showcase.
