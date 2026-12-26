# Finding a fragile clock before it could change a read

A cast one millisecond before the barriers drop belongs to setup. One at the drop belongs to the opening. Mixing those windows would make the map persuasive for the wrong reason.

Codex helped implement the event reader, tests and offline interface. The first reader used a formatted scan to turn UTC text into integers. A command-line scan with the Clang-Tidy binary shipped in JetBrains CLion 2026.3.2.1 flagged unchecked string-to-number conversion. The revised reader checks separators, requires complete numeric fields with `std::from_chars`, validates calendar dates and handles fractional seconds across midnight.

The regression suite now checks impossible dates, a month outside the calendar, a malformed seconds field and an invalid fractional suffix. The valid midnight example spans 101 milliseconds. Separate boundary checks classify casts at −1, 0, 14,999, 15,000 and 40,000 milliseconds. The same analysis also prompted a constant landmark table and reserved job storage. A repeat scan reported no remaining project diagnostics for the selected checks.

## Tooling record

The Linux build used CLion distribution **CL-263.9005.122**. Its bundled CMake, Ninja and CTest configured, built and tested the C++ project with GCC 14. The bundled Clang-Tidy analyzed both entry points against the compilation database. The following command reproduces the analysis on Linux with the CLion installation root in `CLION_HOME`.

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

The desktop IDE could not start in the build environment. This record covers the bundled command-line tools only. The project’s existing `.idea` directory predates this work. No use of Junie or Air is claimed.
