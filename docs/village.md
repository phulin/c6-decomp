# Tribal villages

The [function records](functions/village.tsv) cover the [player component, selection and activation](../src/GameCore/Player/Goody_Hut.cpp) and [reward effects](../src/GameEffects/Effects/GoodyHut.cpp). Evidence comes from the pinned Linux XP2 library, the local inventory and the player component review in `c6-re/docs/linux-player-components.md`. The three Scout entries below use existing original captures. No new engine run was made.

## Ownership and selection

Bind one `GameCore::Player::Goody_Hut` to the shared starting grants manager for each player. Supply the categories in collection order, their subtype references in native order and resolved XP2 flags, hashes and modifier definitions. Initialize after supplying the categories. The participant flag defaults to the configured slot and can be supplied independently. Reset zeroes all category counts and clears the applying flag. Uninitialization only invalidates the archive ID.

`GetNewType` counts valid positive-weight subtypes for each matching category. A missing improvement reference matches any improvement. The initial Q8 weight uses the size of the entire category collection times the category weight. Each previous selection halves the weight, with values below two becoming one before the next iteration. Round to the nearest integer after all reductions, rounding halves up. The weighted draw uses the low 16 bits of the total. The selected category is checked again before the second draw over subtype weights. The int specialization at `0x2b07ad0` and its sum at `0x2b08f80` match the existing starting grants operations. The implementation reuses those operations. Both draws consume gameplay RNG even for singleton pools. Increment only the selected category, after selecting a subtype.

`IsValid` prefers the unit if both inputs exist. City count comes from the actor's live city order. Trade capacity and relic vacancies belong to the component owner. The heal threshold is the global maximum hit points divided by the subtype's Heal field. Only unit entry checks upgrade era, experience, health, met living minors and visible strategic resources below cap. The stockpile query deducts reservations. Plot entry requires ownership and rejects unit-only rewards. A missing city can still leave a selected reward counted.

## Applying rewards

The reentry guard is set before selection. A null selection branches from `0x2b06e02` to the return path at `0x2b06dd4`, bypassing the clearing store at `0x2b0713d`. A later call therefore does nothing until reset or another explicit change to the flag.

Unit activation completes movement before the unit signal. Plot activation signals only with a resolved owning city. Both paths apply fresh modifier instances in order, using the unit or city as the attachment subject. The host supplies the definitions and any extra subscribers. The supplied trigger observers run after attachment. Bind `complete_movement` to the active operations manager to deliver the movement event. The fallback clears the pending bit. Bind `unit_start` to check human promotion notifications, sharing flags with `GameCore::Unit::Experience`. Only human recon units receive the separate activation XP, after the reward and before the notification check and report. The visualization-only argument pass and localization are omitted.

At `0x234fc90` and `0x234fe10`, the two boost effect initializers convert the resolved Q8 `Amount` to whole grants and use source 1 by default. Only the exact string `CAPTURED_CITY` selects source 7. The apply routines at `0x234fdb0` and `0x234ff30` pass both values to the player, then return false. The direct tests observe the source through the player boost event and notification. Argument lookup is external.

The [tests](../tests/GameCore/Player/Goody_Hut.cpp) exercise gold, inspiration and technology boosts, technology grants, experience, healing, relic creation, influence, favor, strategic stock and the existing governor points effect. A nearest-city collection routes population and unit grants through live city managers. Upgrade uses the first target less than two eras ahead, with civic chronology overriding technology. It removes the improvement before creation, requests delayed death for the old unit and carries damage, XP, level, embarkation, charges and promotions onto the replacement. [Unit upgrade](unit_upgrade.md) supplies the level and promotion reset calls. Embarkation and processed-turn subscribers can be bound separately. The selected rules catalog gives this reward zero weight, so the upgrade test uses a synthetic case.

## Archived comparisons

The action directories in `c6-re/artifacts/linux-village-research-boost/native-{1,2,3}` contain paired `village-entry-before` and `village-entry-completed` player and RNG records. The seven indexed counters start at zero. The Scout in `wonder-village.jsonl` is at level two with 15 XP before entering improvement 9. The empty city container and early turn exclude the city-dependent and later rewards. The replay supplies the three remaining eligible subtypes across all seven category positions, assuming no qualifying minor contact, damage or strategic resource. It uses the same Ancient reference orders as the [research](research.md) and [civics](civics.md) tests. Eligibility is tested separately.

| Original | Gameplay seed and call count before | After | Counter increment | Scout XP after | Other checked changes |
|---|---|---|---|---:|---|
| native-1 | `405053c0` 614 | `06aff03e` 616 | Military | 40 | Level remains two |
| native-2 | `febe2ca5` 612 | `b8d3e488` 615 | Science | 20 | Bronze Working boost and 7936 Q8 research |
| native-3 | `2b40c539` 614 | `997a752c` 617 | Culture | 20 | State Workforce inspiration and 6912 Q8 culture |

All seven counters, the indicated RNG endpoints and Scout XP match per case. The two boost comparisons now start before category selection. The archive checks cover selected results, without replaying movement, map cleanup, the complete player records or the general modifier system. The archived records do not establish source attribution. The other rewards, exceptional branches and listener ordering have only instruction-derived or synthetic evidence.
