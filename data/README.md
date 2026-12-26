# Local data

Keep the licensed [GRID starter](https://github.com/cloud9esports/stl-hackathon-2026-grid-starter) outside this checkout. Use the data root described in the [build instructions](../README.md). The old synthetic file under `sample/` is an early schema sketch. It is not a GRID feed and contributes no statistics. The tests build their synthetic rounds in memory.

The distributed HTML contains aggregate scouting results. Raw feeds, supplement rows, event IDs, exact player tracks and per-round extracts must stay local. Do not commit `out/` or any audit log. Review the [starter license](https://github.com/cloud9esports/stl-hackathon-2026-grid-starter/blob/main/LICENSE.md) before accessing data. Use is limited to the hackathon period and purpose.
