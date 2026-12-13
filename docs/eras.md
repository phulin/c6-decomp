# Player and world eras

The [function records](functions/eras.tsv) cover player activation, the world countdown, age assignment, threshold shifts and dedication state. The address evidence comes from the pinned Linux XP2 module in [HANDOFF.md](../HANDOFF.md). The local research notes `c6-re/docs/linux-player-eras.md` distinguish the two player era fields. The notes in `c6-re/docs/native-arena-city-rich-era-choice.md` identify the remaining-choice counter and the external operation boundary.

## Live inputs

Construct `eras::GameEras` with the initializer, Great People, game techs, game culture and score eras. Supply the same era collection indexes and chronology to each manager. Set the speed and definition rows before calling `Reset` for a new game. This clears score history and initializes 64 rows. The Great People world era backs `GetCurrentEra`. Assignments also update the tech and civic cost contexts.

* `initializer.lists.majors` supplies alive major IDs in native manager order. The processor supplies human, alive and major flags. Each player's tech and culture bindings supply acquired items. An absent binding represents no acquisitions.
* Each city in the initializer's city order needs a borrowed cultural identity and growth inputs. Keep those views current after ownership changes. The player loyalty binding receives the excess score on a Golden Age. For a nonzero Dark Age loss percentage, supply the difficulty row, free city IDs, identity pressure context and a transfer manager. The host performs the actual transfers.
* Era durations carry the resolved XP1 minimum and maximum and the XP2 score adjustment. Great People supplies ordinary speed adjustment for turns. Thresholds use the separate scaling table on `rules.speed`. The default is Standard. For example, Quick uses 67% for turns and 90% for threshold scaling type `0x50b150fa`. An exact duration override takes precedence, with a zero result falling back to the ordinary cost percentage.
* Effects run synchronously. Preserve active iteration orders and bindings while a callback runs. Agenda selection, event listeners, history lookups, human decisions and command legality belong to the host. The model excludes log-only top moments, archives and presentation.

## Activation and transition order

At `0x2aeead0` each of the technology and civic definition scans starts from the first chronological era. The first owned entry at the highest chronology wins within a scan. Equal chronologies across scans favor the technology. Player activation at `0x2aeea80` calls the existing initializer's `SetEra`, then records the world era after its signals. The personal era can move back from the starting era. Reset clears only the personal field.

The world turn at `0x2996cd0` calculates initial shifts before announcing the starting era. At the minimum turn less the countdown, half or more of living majors ahead is sufficient. The maximum turn less the countdown forces readiness after the minimum check. The announcement uses the full count. A count of ten becomes nine immediately and the transition happens when a turn enters the decrement with zero. The final era skips the countdown.

On transition, the previous scores move into the older snapshot. Current scores and thresholds are copied to previous, and current points continue accumulating. Each major loses old dedications, gets the next era's filtered choices, then receives both notifications if human. The ages capability gates age processing and random agenda selection. The world era change follows both.

At `0x2997bf0` each major clears dark then golden. A score at least the golden threshold starts a Golden Age, and a score below the dark threshold starts a Dark Age. Recovery from dark to golden raises the selection limit. Heroic status requires golden and more than one active plus remaining choice. The low-level `Commemorate` mutator checks definition and remaining count. An external operation validator must enforce eligibility and uniqueness.

Thresholds start at the player's cumulative score plus the speed-adjusted base. Both add the same eleven signed shifts and floor at zero after summation. The shifts cover extra cities, amenity shortfalls, government, incomplete current and older technologies and civics, past golden and dark ages, the reset slot at index 9, and the XP2 era adjustment. Government returns zero in this build. Recalculation reports before the new historical age shift is added.

Dark Age losses exclude capitals, rank ascending raw identity pressure, then round a single-precision percentage of the eligible count. A nonzero percentage takes at least one eligible city. Above 28 cities median partitions can reorder ties before the final stable sort. The first living Free Cities player receives transfers in rank order.

## Espionage dedication

`AdjustPlayerEraScorePerSpySuccessfulMission` accepts the resolved signed Q8 `Amount`, defaulting to zero. Applying or removing the effect requires an attached game. The current player's modifier at offset `0x64` changes by the whole amount or its negation. Valid slots report the change even for zero. The same score row carries this modifier into the era snapshots. The catalog below gives `COMMEMORATION_ESPIONAGE_QUEST` an amount of one.

At `0x299595b` through `0x2995c2a`, the same subscriber is attached to ten offensive [spy mission](spy_operations.md) signals. The subscriber at `0x299cd40` needs a target city and a nonzero modifier. It ignores detection and adds the signed amount to score category 15 using [ChangeEraScore](score.md). The host supplies effect arguments and delivery. The tests check the modifier, both detection states, missing city, invalid player, signed overflow and the separate reports for modifier and points.

## Verification and limits

[Direct tests](../tests/eras.cpp) use synthetic game state, including reordered era definitions, disabled nodes, missing references, threshold overflow, the two countdown boundaries, score snapshots, tied city ranks and signal ordering. The fixture consumes one gameplay draw in the supplied agenda callback. No direct RNG call was found in the era functions. Actual subscriber RNG remains external.

The read-only catalog `c6-re/artifacts/linux-village-research-boost/native-3/rules/gameplay.sqlite` (SHA-256 `c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e`) supplies the checked XP2 defaults. These include base thresholds 28 and 14, Ancient adjustment −3, ten countdown turns, 40 and 60 turn bounds through Information, and the Quick scaling example. The tests verify the reconstructed logic against instruction-derived expectations. No live engine run or archived transition comparison was performed for this component.
