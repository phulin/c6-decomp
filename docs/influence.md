# Influence points and envoy grants

`GameCore::Player::Influence` holds one player's signed Q8 progress and base rate, the earning switch, whole-point cost, envoys per award, available envoys, whether the player has considered sending them and six signed bonuses for free or duplicate envoys. A token here means one envoy. `Context` supplies player and civilization-level facts, city count, alliance inputs, the total government bonus, government rows indexed by ID and the speed cost percentage. Use −1 for an absent player, ally or government. The default speed percentage of 100 also covers an absent speed definition.

## Evidence

Linux XP2 Steam build 15296837, `libGameCore_XP2.so` SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. The inventory linked from `c6-re/docs/native-arena-current-stack-perf.md` shows the turn calling the award check and eligibility predicate in `accepted-inline-stack-perf-100r/perf-script.txt` lines 6603–6605. The following module-relative addresses come from the supplied binary.

| Operation | RVAs | Observed behavior |
| --- | --- | --- |
| Construction and reset | `0x2b1f5f0`, `0x2b202b0` | Considered starts true. Reset clears the point and token fields, the earning restriction and all four duplication amounts. Archive field names begin at `0x2f61f48`. |
| Can give or receive influence | `0x2b20960`, `0x2b21ec0` | Require a live owner and the corresponding civilization level flag. |
| Can receive from, give to, give to any | `0x2b210a0`, `0x2b21000`, `0x2b20f90` | Check sender ID 0–63 and recipient's block vector. Giving also requires contact. No token balance check here. |
| Spend an envoy | `0x2b21140` | Reject a nonpositive balance before the free grant. Debit one only after the free grant succeeds and logs. |
| Grant a free envoy | `0x2b21180` | Check eligibility, apply the four conditional bonuses separately, give one base token, then log the sender, recipient and original suzerain comparison. |
| Count tributaries and diplomacy alliance bonus | `0x2b21660`, `0x2aab950` | Count matching suzerain IDs among live players. Use the ally for alliance type hash `0x5ede01e0` and the owner's integer points per ally tributary. |
| Set earning restriction and compute rate | `0x24287f0`, `0x2b20a00` | With no cities or earning disabled, return zero. Otherwise add alliance points to base before applying bonus `0xe96ca959`. Multiply the integer percentage by binary32 0.01, convert to Q8, multiply by the combined rate and add. |
| Set and change base, earned | `0x2b216f0`, `0x2421460`, `0x2b24310`, `0x2b25800` | Add with 32-bit wrap then clamp at zero. Only earned points require giver eligibility. |
| Set and change threshold, award size | `0x2b243a0`, `0x2b25a60`, `0x2b24400`, `0x2b25a90` | Same wrap and lower bound. No automatic conversion in setters. |
| Set and change balance, set considered | `0x2b21770`, `0x2423e90`, `0x2b217f0` | Report and request a notification before clearing considered on an increase. Compare the clamped value saved before callbacks. A changed considered flag requests another notification then a blocking refresh. |
| Award check | `0x2b20ae0` | For eligible players at or above a positive cost, floor the Q8 quotient. Credit all tokens before removing points, even for a zero-sized award. |
| Government enacted and retracted | `0x2b234a0`, `0x2b23570` | For matching owner, add or subtract base, speed-adjusted threshold and token count in order. Check awards and request notification even for government −1. A missing definition skips both. |
| Turn accrual and notification request | `0x2b208e4–0x2b2091a` inside `DoTurn` at `0x2b207a0`, `0x2b20be0` | For a giver, add income even when zero, check awards and request notification. |
| Numeric dependencies | `0x1fceb70`, `0x1fceb20`, `0x1fe55e0`, `0x20de360`, `0x2be38b0`, `0x2be3300`, `0x2b9c990`, `0x1fccdb0` | Fixed-point float assignment, multiply, divide, floor and game speed scaling. Speed scaling clamps the Q8 result before arithmetic shift to whole points. Retraction negates the adjusted result. |

## Component lifetime and notifications

The GNU constructor symbols share RVA `0x2b1f5f0`. The default `GameCore::Player::Influence`, [EnvoyPlayer](envoy_orders.md) and levy records together represent one component. The parent starts absent, the suzerain and levy counter start at −1, and the considered flag starts true. The simulation keeps fixed storage for the 64 player slots and sizes three Q8 yield vectors from the loaded definition count. Archive registration and memory layout are outside the simulation.

`GameCore::Player::Influence::EditPlayer` returns the player instance bound during
player initialization, envoy game binding or hotseat setup. Standalone
influence snapshots can still use the numeric owner ID. Accessing an
unbound parent raises a local error.

Call `EnvoyPlayer::Initialize` on a fresh set of records. It binds the parent by slot ID, calls the optional logging hook, resets gameplay fields and sets the initialization flag. A repeated call leaves the binding and state alone. Reset at `0x2b202b0` preserves the parent, the initialization flag and the current considered flag. It clears balances, modifiers, receipt histories, restrictions, discounts, copy counters, yield rates, control and levy state without invoking gameplay setters. Uninitialization at `0x2b206f0` clears only real, virtual, modifier, maximum and blocked sender entries and drops the initialization flag. Existing callers supplying initialized snapshots can still populate the fields directly.

`CheckSendTokenNotification` at `0x2b20be0` always requests type `0x579b28d1` for the owning player. It has no eligibility, balance or considered test. The observer receives the state, including the bound owner ID, and the request. Award, government, consideration and turn calls use this same boundary.

## Sending an envoy

The prior Linux notes in `c6-re/docs/declare-war-report-boundary.md` and `c6-re/docs/linux-first-contact-consumers.md` identify the eligibility reads and civilization level gates. The grant sequence below comes from disassembly of the matching XP2 library. [Function and test index](functions/influence.tsv).

1. Both entry points reach `CanGiveTokensToPlayer` before the first recipient query. Only `GiveTokenToPlayer` requires a positive balance. A rejected attempt leaves it unchanged and emits no signal.
2. Remember whether the sender is the recipient's suzerain. If the signed total received is less than or equal to the virtual count, apply the first-token amount. The two getter results include the recipient's modifier calculations.
3. Read the current suzerain again. A different player with a different government qualifies for the rival-government amount. This comparison sees any change of control caused by the first grant.
4. Check for a trade route in either direction between sender and recipient, then a shared majority religion other than −1. Apply each matching amount immediately, even zero. Give one more token and log using the original suzerain comparison. A paid grant now debits one from the sender's current balance.

[EnvoyOrders](envoy_orders.md) implements `EnvoyEffects` with live receipt counts, suzerain changes, religious pressure, favor and ordered signals. The caller can also supply a custom implementation. The `FreeToken` and `PaidToken` tests use a recording recipient, including changes of control and newly available bonuses between grants. Neither sender function draws RNG directly. No native grant comparison was run.

For the native player stream, see [Congress and Influence records](player_council_stream.md).

## Archived comparisons

The tests encode selected field expectations from two existing Linux captures under `c6-re/artifacts`. To locate the fields, search the player stream for the unique little-endian base Q8, earning restriction byte, threshold and award tuple. Read the preceding signed 32-bit progress and following signed 32-bit available count. This interpretation follows constructor order and the observed changes. It is independent of a full stream decoder.

- `linux-international-trade-completion/native-2/action`, identified by `international-trade-completion-native-2.json`. Player 0 progresses from zero at offset 89076 in the before stream to 6144 Q8 at offset 99157 in the round 24 stream. Each of the 24 route-round after streams shows exactly 256 more than the previous state, base 256, earning allowed, threshold 100, one token per award and none available.
- `linux-small-city-government/frozen-5e6b0ca9/source/artifacts/native-small-city-government-1/action`, identified by `government-native-91022.json`. Player 0's progress at offset 74580 before and 74612 after is 768 Q8. Base rises from 256 to 768 on changing Chiefdom to Autocracy. The other four fields retain the same values as above. Intermediate and final government command random streams share SHA-256 `ec481933e71f5ef33749221c5f9413fa3a725e37ec57c96c0bfc4e57153be094`.

## Limits

No native engine run. Awards, speed adjustment, bonuses, eligibility and signal order use instruction-derived tests. These paths have no direct random draws. Observers synchronously expose event `0xd35e571d`, notification request `0x579b28d1` and blocking refresh in call order. Subscriber effects, notification delivery and blocking calculation are external. Invalid government indexes act as missing rows. A positive threshold wrapping to zero Q8 raises a domain error instead of a native divide fault.

`AccrueTurn` covers the points and award segment. Bind [levies and sight](dismissal_commands.md) in `PlayerUpkeep` for the full influence turn at `0x2b207a0`. Its [function record](functions/dismissal_commands.tsv) includes activation coverage. Use [EnvoyOrders](envoy_orders.md) for suzerain updates. The [envoy effects](envoy_orders.md) cover selected modifiers. Their registration and policy selection remain external. Supply the resolved ally, current live suzerain IDs, recipient contact and block facts, and matching government rows from the active ruleset.
