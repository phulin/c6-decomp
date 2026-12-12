# Civic progress and inspirations

`c6::civics` takes a resolved civic graph and independent player culture records. IDs are signed collection indexes. One culture is 256 signed Q8 ticks. The caller supplies the final culture yield, including the rate change, and any resolved anarchy or age transition. Use `CanProgress` separately from direct queue edits.

## Linux XP2 evidence

The entries below are module-relative addresses in Steam build 15296837 of `libGameCore_XP2.so`, SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. They identify the disassembly used for this implementation.

| Operation | RVAs | Observed behavior |
| --- | --- | --- |
| Game availability, lookup, count and prerequisites | `0x2978310`, `0x2978330`, `0x29783c0`, `0x29785a0` | Prefer a positional match, then the first matching node. The definition count sizes the player vectors in reset at `0x2a6f5e0`. |
| Game and player cost, maximum era | `0x29783d0`, `0x2a73d00`, `0x26ade70` | Whole node cost of −1 falls back to the definition. Apply era change by chronology, then speed. Clamp nonpositive Q8 before whole conversion. A missing node returns −1. |
| Ownership, progress, boost reads and acquisition | `0x2a73e70`, `0x2a73d20`, `0x2a76710`, `0x2a764b0` | Reads mask inactive nodes. SetCivic writes the raw bit before the activity test. Repeat counts increase only for active repeatable reacquisitions. |
| Counts, percentages and remaining choices | `0x2a77590`, `0x2a77500`, `0x2a77ee0`, `0x2a7d540` | Completed count checks ownership across definitions. Percentage counts the game iteration vector over the definition count. Repeatable entries keep the tree open. |
| Visibility, eligibility, current choice and queue changes | `0x2a773d0`, `0x2a77300`, `0x2a72420`, `0x2a73c00`, `0x2a73ed0`, `0x2a74130`, `0x2a80560`, `0x2a80730` | One known prerequisite reveals a hidden civic. All are needed to progress. A single front insertion removes the first match. Bulk insertion removes all overlaps on the lower priority side. |
| Turns left and path estimate | `0x2a73c60`, `0x2d57990`, `0x2a73d90` | Include signed overflow, even if negative. Sum each prerequisite path, counting common ancestors again. Negative turns use ten times the whole cost. |
| Current and targeted progress changes | `0x2a774c0`, `0x2a72450` | Unavailable targets bank the delta. Strict excess replaces prior overflow. |
| Stored culture and tourist counts | `0x27cb400`, `0x203f060` | GetLifetimeCulture copies all 32 Q8 bits via the fixed-point copy constructor and assignment. GetStaycationers reads the signed count without recomputing it. |
| Absolute progress, lifetime culture and domestic tourists | `0x2a76d90`, `0x2a77240` | Cap at cost, store, then credit only a positive difference to lifetime culture. Recompute staycationers from whole lifetime culture divided by the parameter, minus the supplied outgoing tourists. A nonpositive divisor gives zero. On completion acquire, reset progress, set flag and ID, and remove the acquired prefix if current. |
| Turn state queries | `0x27cb5b0`, `0x27cb5c0`, `0x27cb5d0` | The completion flag, signed civic ID and government consideration flag are independent reads. The ID remains readable after the flag clears. |
| Culture phase and end turn | `0x2a71e10`, `0x2a736c0` | Culture resets the completed ID and government consideration, then consumes overflow once. No selection banks the total and sets the completion flag. Ending anarchy or starting a dark or golden age also sets it. End turn clears only the flag. |
| Inspiration eligibility | `0x2a77600`, `0x2842910` | First matching definition checks referenced object prerequisites. A boosting technology must be unknown with its prerequisites known. Otherwise boost kind 33 checks available unique districts. |
| Inspiration award and reversal | `0x2a76770`, `0x2842cd0`, `0x1fe55e0`, `0x1fe7310`, `0x2a776e0` | Direct triggering has independent guards. Mark before definition lookup. Convert the whole nominal award to a Q8 ratio, multiply by 100, add the modifier, scale and truncate again. Limit to remaining cost. Reversal clears the boost and all progress without reducing lifetime culture. |
| Random grants and removal | `0x2a77740`, `0x2a779e0`, `0x2a77cc0`, `0x2a77e50`, `0x28428c0`, `0x2a81180`, `0x2a9b3b0` | Build the pool once. Villages choose earliest eligible chronology using game iteration, then draw from era reference order. Each removal draws once with a 16-bit bound and preserves order. Free civics use currently eligible unowned choices. |
| Acquisition listener | `0x2a794e0` | A major's completion can set nonmajor, nonbarbarian progress to cost minus one. At least half of alive majors must own the civic, rounded up with minimum one. |

## Archived observations

Tests encode selected field values from original player streams. Both local gameplay catalogs have SHA-256 `c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e`. The defaults for later and earlier eras are +20% and −20%, and culture per citizen is 100. Each player record had 61 entries per civic array.

- `c6-re/evidence/linux/civic-native-batch-28119.json` identifies the Code of Laws captures. In the archived action directory, player 0's acquisition, inspiration and progress arrays start at byte offsets 14486, 14795 and 15104. The two direct changes of 2560 Q8 advance progress from zero to 2560 and, in a separate case, from 3840 through completion. The latter leaves zero progress, 5120 lifetime culture, 1280 overflow, the acquisition bit and completion markers set, and an empty queue. Player 62 gains 4864 progress and lifetime culture. Tests invoke that listener separately. The four gameplay random records are identical.
- In `c6-re/artifacts/linux-village-research-boost/native-3/action`, compare player 0 between `village-entry-before` and `village-entry-completed`. State Workforce, index 4, gains the inspiration flag and 6912 Q8 progress and lifetime culture. Code of Laws stays selected. The 40% award on cost 70 becomes 27 whole culture after ratio conversion.
- Gameplay RNG changes from seed `0x2b40c539` at call 614 to `0x997a752c` at call 617. The test conditionally uses the final draw, starting from `0x882344df` at call 616 with Ancient references in definition order. Both the second and third draw select index three with a bound of six. The endpoints alone cannot identify the reward draw or establish the pool order.

## Limits

The rest of the tests use instruction-derived cases. No engine ran for this work. The model assumes valid resolved references, aligned definition arrays and positive costs for inspiration calculations. A zero-cost inspiration only marks the flag locally to avoid division by zero. Invalid reversal indices, inconsistent storage on progress writes, cyclic estimates and unsupported speeds are local input errors.

The model covers player-owned civic changes. It omits tree construction, yield calculation, tourism flows, government and policy effects, team sharing, unit and district cost updates, and event dispatch. The caller supplies outgoing tourists and calls the acquisition listener independently. The tests do not replay full turns, all village effects or complete player streams.
