# Tribal villages

Evidence comes from the pinned Linux XP2 library, the local inventory and the player component review in `c6-re/docs/linux-player-components.md`. The three Scout entries below use existing original captures.

## Ownership and selection

Supply the categories in collection order, their subtype references in native order and resolved XP2 flags, hashes and modifier definitions.

`GetNewType` counts valid positive-weight subtypes for each matching category. A missing improvement reference matches any improvement. The initial Q8 weight uses the size of the entire category collection times the category weight. Each previous selection halves the weight, with values below two becoming one before the next iteration. Round to the nearest integer after all reductions, rounding halves up. The weighted draw uses the low 16 bits of the total. The selected category is checked again before the second draw over subtype weights. The int specialization at `0x2b07ad0` and its sum at `0x2b08f80` match the existing starting grants operations. Increment only the selected category, after selecting a subtype.

`IsValid` prefers the unit if both inputs exist. City count comes from the actor's live city order. Trade capacity and relic vacancies belong to the component owner. The heal threshold is the global maximum hit points divided by the subtype's Heal field. Only unit entry checks upgrade era, experience, health, met living minors and visible strategic resources below cap. The stockpile query deducts reservations. Plot entry requires ownership and rejects unit-only rewards.

## Applying rewards

The reentry guard is set before selection. A null selection branches from `0x2b06e02` to the return path at `0x2b06dd4`, bypassing the clearing store at `0x2b0713d`. A later call therefore does nothing until reset or another explicit change to the flag.

Unit activation completes movement before the unit signal. Plot activation signals only with a resolved owning city. Both paths apply fresh modifier instances in order, using the unit or city as the attachment subject. The fallback clears the pending bit. Only human recon units receive the separate activation XP, after the reward and before the notification check and report.

At `0x234fc90` and `0x234fe10`, the two boost effect initializers convert the resolved Q8 `Amount` to whole grants and use source 1 by default. Only the exact string `CAPTURED_CITY` selects source 7. The apply routines at `0x234fdb0` and `0x234ff30` pass both values to the player, then return false.

## Archived comparisons

The action directories in `c6-re/artifacts/linux-village-research-boost/native-{1,2,3}` contain paired `village-entry-before` and `village-entry-completed` player and RNG records. The seven indexed counters start at zero. The Scout in `wonder-village.jsonl` is at level two with 15 XP before entering improvement 9. The empty city container and early turn exclude the city-dependent and later rewards. Eligibility is tested separately.

| Original | Gameplay seed and call count before | After | Counter increment | Scout XP after | Other checked changes |
|---|---|---|---|---:|---|
| native-1 | `405053c0` 614 | `06aff03e` 616 | Military | 40 | Level remains two |
| native-2 | `febe2ca5` 612 | `b8d3e488` 615 | Science | 20 | Bronze Working boost and 7936 Q8 research |
| native-3 | `2b40c539` 614 | `997a752c` 617 | Culture | 20 | State Workforce inspiration and 6912 Q8 culture |

All seven counters, the indicated RNG endpoints and Scout XP match per case. The two boost comparisons now start before category selection. The archived records do not establish source attribution.
