# How Crossread tests a tactical read

A heatmap answers where a team acts. A coach also needs to know when that information changes a decision. Crossread compares an opening with its absence, checks what happened in a later match and gives analysts a way to locate the rounds on film.

## Sample

The study uses Cloud9 GC’s four Lotus maps on patch 13.02 in the Swiss stage of Game Changers NA Split 2, followed by its Lotus playoff map on 13.05. The four Swiss maps provide 44 attack and 39 defense rounds. The later map contributes eight attack and twelve defense rounds. The [official event feeds and ability supplements](https://github.com/cloud9esports/stl-hackathon-2026-grid-starter) are read from a local directory. The five series identifiers are the fixed input list in [main.cpp](../src/main.cpp).

The report keeps 3,280 of 3,291 GRID cast events. A missing or poor-quality location is omitted without removing its round. Only matches with one feed session, a finished valid series and a reconcilable Lotus score are accepted. The implementation targets the five named series. Other maps and arbitrary feed corrections need separate validation.

## From the feed to a counted round

1. [The reader](../src/feed.hpp) streams compressed JSON Lines with libzstd, filters for relevant envelopes and parses all their events. One job runs per series. Round starts select Lotus. The freeze-end snapshot supplies the side, player IDs, agents, inventory and live clock origin. A completed round must have a winner. The engine checks the final score and rejects relevant in-round rollbacks it cannot reconcile.
2. Join only in-feed casts with supplement quality `ok` by event ID. Cross-check the game, player, timestamp and ability. Use interpolated cast position and facing. Times are wall time relative to barrier drop, split into buy, [0,15), [15,40) and 40 seconds onward. Pauses can affect late buckets.
3. [The analyzer](../src/analysis.hpp) converts centimetres to metres and associates a cast with the nearest of 27 rounded [Lotus landmarks](https://valorant-api.com/v1/maps/2fe4ed3a-450a-948b-6d6b-e89a78e680a9). The display plots world Y horizontally and negative X vertically. It is a schematic. Walls, elevation and a projectile’s final position cannot be inferred. Arrows use the circular mean of normalized horizontal facing, rounded to 15 degrees. They appear when at least three Swiss directions are usable and their rounded mean resultant length reaches 70%. Each round contributes its first cast at that origin.
4. Count at most one hit per round for each player, agent, side, ability, phase and origin. Different origins can overlap. In the opponent view, pool by agent across teams. Eligible rounds require that agent on the selected side, including rounds without a cast. The Swiss shortlist needs three hits across at least two matches. The library percentage is the most frequent qualifying origin divided by all eligible Swiss rounds. The playoff cannot introduce new candidates.
5. For each plant, classify the planter by Y in metres. Above 25 maps to A, below −20 maps to C and the middle band maps to B. No plant is a separate outcome. The chart tracks the most frequent Swiss plant site with the setup, breaking ties alphabetically. Compare its rate against all other eligible rounds. Reuse that site and origin for the later match. The evidence table exposes every site and no-plant count. Late casts can occur after the plant.
6. Operator possession counts team rounds with at least one copy at barrier drop. Carrier percentages count player starts. Kill origins use positive Operator weapon-kill deltas and the shooter position. Purchases, missed shots, hold duration and mid-round transfers cannot be inferred from these snapshots. The Operator tab pools all five matches.

## Worked example

| Cloud9 GC attack | A | B | C | No plant | Total |
| --- | ---: | ---: | ---: | ---: | ---: |
| Swiss, opening C Lobby Haunt | 5 | 1 | 14 | 3 | 23 |
| Swiss, other rounds | 7 | 5 | 3 | 6 | 21 |
| Playoff, same setup | 1 | 0 | 2 | 0 | 3 |
| Playoff, other rounds | 1 | 1 | 1 | 2 | 5 |

A C finish was 46.6 percentage points more common in matching Swiss rounds. The next scrim can reuse the opener on an A finish and track the first defender rotation. A repeated setup need not give away the destination. The buy-phase Toxic Screen near A Lobby appeared in all 44 Swiss attack rounds, leaving no comparison group.

## Interpretation and verification

These are exploratory associations. We looked at multiple setups, the matches share players, and the later sample is small. A changed opponent, economy, patch or game plan could explain the difference. A cast origin may be invisible to an opponent. Use the private VOD queue to verify what could actually be seen or heard. Recommendations are deterministic practice prompts. They do not predict wins.

The C++ suite exercises stream truncation, line boundaries, timestamps, recasts, roster eligibility, side inversion, held-out isolation and inventory. The browser suite checks 788 combinations of profile, origin, stage and layer, six viewport widths, note persistence, export and optional local evidence. Release and sanitizer builds produced identical reports on the five maps. LeakSanitizer could not run under the development environment’s process tracing, so the checked run used address and undefined-behavior instrumentation with leak detection disabled.
