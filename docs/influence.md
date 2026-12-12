# Influence points and available envoys

`c6::influence::PlayerInfluence` holds one player's signed Q8 progress and base rate, the earning switch, whole-point cost, envoys per award, available envoys and whether the player has considered sending them. A token here means one envoy. `Context` supplies player and civilization-level facts, city count, alliance inputs, the total government bonus, government rows indexed by ID and the speed cost percentage. Use −1 for an absent player, ally or government. The default speed percentage of 100 also covers an absent speed definition.

## Evidence

Linux XP2 Steam build 15296837, `libGameCore_XP2.so` SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. The inventory linked from `c6-re/docs/native-arena-current-stack-perf.md` shows the turn calling the award check and eligibility predicate in `accepted-inline-stack-perf-100r/perf-script.txt` lines 6603–6605. The following module-relative addresses come from the supplied binary.

| Operation | RVAs | Observed behavior |
| --- | --- | --- |
| Construction and reset | `0x2b1f5f0`, `0x2b202b0` | Considered starts true. Reset clears the five numeric fields and the earning restriction. Archive field names begin at `0x2f61f48`. |
| Can give or receive influence | `0x2b20960`, `0x2b21ec0` | Require a live owner and the corresponding civilization level flag. |
| Can receive from, give to, give to any | `0x2b210a0`, `0x2b21000`, `0x2b20f90` | Check sender ID 0–63 and recipient's block vector. Giving also requires contact. No token balance check here. |
| Count tributaries and diplomacy alliance bonus | `0x2b21660`, `0x2aab950` | Count matching suzerain IDs among live players. Use the ally for alliance type hash `0x5ede01e0` and the owner's integer points per ally tributary. |
| Set earning restriction and compute rate | `0x24287f0`, `0x2b20a00` | With no cities or earning disabled, return zero. Otherwise add alliance points to base before applying bonus `0xe96ca959`. Multiply the integer percentage by binary32 0.01, convert to Q8, multiply by the combined rate and add. |
| Set and change base, earned | `0x2b216f0`, `0x2421460`, `0x2b24310`, `0x2b25800` | Add with 32-bit wrap then clamp at zero. Only earned points require giver eligibility. |
| Set and change threshold, award size | `0x2b243a0`, `0x2b25a60`, `0x2b24400`, `0x2b25a90` | Same wrap and lower bound. No automatic conversion in setters. |
| Set and change balance, set considered | `0x2b21770`, `0x2423e90`, `0x2b217f0` | Report and request a notification before clearing considered on an increase. A changed considered flag requests another notification then a blocking refresh. |
| Award check | `0x2b20ae0` | For eligible players at or above a positive cost, floor the Q8 quotient. Credit all tokens before removing points, even for a zero-sized award. |
| Government enacted and retracted | `0x2b234a0`, `0x2b23570` | For matching owner, add or subtract base, speed-adjusted threshold and token count in order. Check awards and request notification even for government −1. A missing definition skips both. |
| Turn accrual and notification request | `0x2b208e4–0x2b2091a` inside `DoTurn` at `0x2b207a0`, `0x2b20be0` | For a giver, add income even when zero, check awards and request notification. |
| Numeric dependencies | `0x1fceb70`, `0x1fceb20`, `0x1fe55e0`, `0x20de360`, `0x2be38b0`, `0x2be3300`, `0x2b9c990`, `0x1fccdb0` | Fixed-point float assignment, multiply, divide, floor and game speed scaling. Speed scaling clamps the Q8 result before arithmetic shift to whole points. Retraction negates the adjusted result. |

## Archived comparisons

The tests encode selected field expectations from two existing Linux captures under `c6-re/artifacts`. To locate the fields, search the player stream for the unique little-endian base Q8, earning restriction byte, threshold and award tuple. Read the preceding signed 32-bit progress and following signed 32-bit available count. This interpretation follows constructor order and the observed changes. It is independent of a full stream decoder.

- `linux-international-trade-completion/native-2/action`, identified by `international-trade-completion-native-2.json`. Player 0 progresses from zero at offset 89076 in the before stream to 6144 Q8 at offset 99157 in the round 24 stream. Each of the 24 route-round after streams shows exactly 256 more than the previous state, base 256, earning allowed, threshold 100, one token per award and none available.
- `linux-small-city-government/frozen-5e6b0ca9/source/artifacts/native-small-city-government-1/action`, identified by `government-native-91022.json`. Player 0's progress at offset 74580 before and 74612 after is 768 Q8. Base rises from 256 to 768 on changing Chiefdom to Autocracy. The other four fields retain the same values as above. Intermediate and final government command random streams share SHA-256 `ec481933e71f5ef33749221c5f9413fa3a725e37ec57c96c0bfc4e57153be094`.

## Limits

No native engine run. Awards, speed adjustment, bonuses, eligibility and signal order use instruction-derived tests. These paths have no direct random draws. Observers synchronously expose event `0xd35e571d`, notification request `0x579b28d1` and blocking refresh in call order. Subscriber effects, reentrancy, notification delivery and blocking calculation are external. Invalid government indexes act as missing rows. A positive threshold wrapping to zero Q8 raises a domain error instead of a native divide fault.

`AccrueTurn` covers only the points and award segment. Visibility, levies, sending envoys, updating suzerainty, policy integration and the turn scheduler remain separate. Supply the resolved ally, current live suzerain IDs, recipient contact and block facts, and matching government rows from the active ruleset.
