# Government and policies

`Simulation::Policies::PlayerPolicies` owns the government, slots, policy flags and prior choices of one player. Supply resolved definition indexes in `Rules`, using −1 for absent references. `Context` borrows the existing civic and technology records. It distinguishes the game's current era from the era returned by the player's era manager. The caller also supplies the start era, age flags, dark policy override (property `0x45c5bd3e`), great person class availability and turn.

The [civics command receiver](civics_commands.md) connects these choices to the message manager. Its cache checks live eligibility and calculates the policy unlock price. Single and batch placement can resolve policy hashes from the rules.

## Linux XP2 evidence

Module-relative addresses below refer to Steam build 15296837 of `libGameCore_XP2.so`, SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.

| Operation | RVAs | Behavior |
| --- | --- | --- |
| Government checks and grant | `0x2a743f0`, `0x2a74440`, `0x2a74490`, `0x2a75b60`, `0x2a75c60` | A grant or an absent or owned prerequisite unlocks a government. Grant only if locked. A change requires a different unlocked target. |
| Adoption and anarchy | `0x2a72100`, `0x21d5ae0`, `0x2a748d0`, `0x2a74900`, `0x2a784f0` | The direct setter accepts any defined target. Store and clear even on same-government rebuild. Record the tier before switching. Usage reads as a Boolean, so reuse adds one to the base duration. During anarchy the target is pending and the turn of adoption is already recorded. |
| Previous choices | `0x2a745e0`, `0x2a9a940`, `0x2a9aed0`, `0x2a74500` | Preserve the previous vector if current slots are absent. Sort occupied entries first, descending by prerequisite civic definition cost, then those without a civic. Consume the first exact slot type and mark the policy active before validation. |
| Slot construction | `0x2a74960`, `0x2a74d40`, `0x2a74d70` | Append base slots, apply additions, first-match removals, current government modifiers, then reverse-scan replacements appended at the end. Restore while at least two slots remain open. Failed validation leaves an active bit and consumed prior entry. |
| Policy grants and eligibility | `0x2a75b20`, `0x2a75bc0`, `0x2a75c10`, `0x2a759d0`, `0x2a74e40`, `0x2a75fa0` | An explicit grant bypasses unlock prerequisites, including the start-era restriction. Placement still applies era indexes, age, current government legacy exclusion and the candidate government's exclusive list. Direct assignment also checks ban, active flag and type or wildcard. Obsolescence is separate. |
| Slot and policy counts | `0x2a75120`, `0x2a75150`, `0x2a74de0`, `0x2a75dd0`, `0x2a756f0`, `0x2a754b0`, `0x2a75e30`, `0x2a75e80` | Fill specific types before wildcards using unlocked counts. Total enacted counts historical bits. Enacted by type counts currently slotted cards by their definition type. |
| Queries and flags | `0x2a75f10`, `0x2a75f20`, `0x2a75f60`, `0x2a73530`, `0x2a73680`, `0x2a76320`, `0x2a761f0`, `0x2a76080`, `0x2a76360`, `0x2a74880`, `0x2a784d0` | Enact cost is zero. Banning an active slotted policy clears its first matching slot before resetting the policy change turn. |
| Assignment and removal | `0x2a760c0`, `0x2a76230`, `0x2a746a0` | During replacement the removal signal sees both active bits and the old slot. Single clear signals after emptying. Bulk clear signals before erasure. Typed clear includes empty slots. |
| Obsolescence | `0x2a73570`, `0x2a73140` | An unlocked successor or unavailable required great person class can obsolete an active policy. Age failure and maximum era chronology are independent checks on the original ID. Each removal sends a signal after clearing the active bit and slot, followed by event 0xd127ff37 with the original policy ID. |

## Policy history and sorting

`StorePreviousGovernmentPolicies` copies a nonempty slot list, then sorts the
stored list even if nothing was copied. At `0x2a9aed0` either empty policy
triggers a signed ID comparison. For occupied slots a missing policy or
civic reference sorts after every resolved prerequisite, even one with
negative cost. Equal definition costs tie regardless of slot type or civic
node cost. Restoration consumes the first matching slot, so ties matter.

The ASL sort wrapper at `0x2a81080` starts with the slot count as its budget.
Through 32 entries, insertion at `0x2a9ad40` keeps ties in arrival order.
Larger ranges use the outward partition at `0x2a9aa50`, collecting ties
around the middle. The median routines at `0x2a9ae30` and `0x2a9af80`
rearrange three samples through 41 slots and nine from 42 onward. The
driver adds half the budget to a quarter, truncating each separately,
then recurses on the smaller side first. If a large range runs out of
budget it uses heap construction and extraction at `0x2a9b000` and
`0x2a9b1c0`. A child tie promotes the right child. Tests pin the order
of distinct slot records with equal priorities, including a forced heap
fallback. These cases derive from the instructions.

## Slot changes and legacy cards

Effect arguments are supplied after definition resolution. `SlotTarget`
borrows the affected player's policy state, culture context and observers.
The three [government slot effects](../include/GameEffects/Effects/Policies.hpp) take different paths.

- `AdjustGovernmentSlotType` adds one slot. At `0x2a751b0` the player stores
  history, clears and rebuilds, resets the policy change turn, then reports
  civic completion. Undo at `0x2a75290` removes only the first matching
  modifier, clears cards of that slot type and calls the government setter
  even if no modifier matched.
- `ReplaceGovernmentSlotType` uses the replaced and added types in that
  order. Both paths clear before calling the setter, so a previous government
  can supply the surviving history. Removal at `0x2a753e0` erases every
  matching pair regardless of its replace-all flag.
- `AdjustGovernmentSlots` takes parallel ordered slot types and signed Q8
  amounts from the argument processor. At `0x23d0bf0` and `0x23d0cb0` it
  applies or reverses each whole unit in input order. Current-government
  changes rebuild and report after each unit. Other changes only update
  the stored signed deltas. Zero rows survive removal.

At `0x2a75cb0`, a building with the unlock flag uses the last government
of its required tier, falling back to the current government. A card
already explicitly granted is skipped. Supply `governments_by_tier` in
definition reference order, including empty rows. With this collection
omitted, the model infers the tier count and references from the government
definitions. The building destruction listener at `0x2a79760` checks city
ownership, then revokes all grants in the tier. It reports each lock before
removing the grant. For an active card, it clears the first matching slot
before resetting the change turn. The host supplies building events.

`SetFavorPerTurnFromPolicy` updates the first matching entry or appends it.
`CalcFavorPerTurnFromCurrentPolicies` sums the lookup for each raw slot
with signed 32-bit wrap. The host supplies the resulting amount to Congress.

## Slot availability

`CanFillAllPolicySlots` builds one temporary record per slot definition.
It spends unlocked cards of each specific type before serving wildcards in
definition order. It includes occupied slots in the demand. Bans and actual
placement restrictions are separate checks. The [Fill Civic Slot decision](blocking.md)
uses this result even when empty slots are allowed.

The temporary buffer at `0x2a756a0` has six inline records. Append at
`0x2a75790` reaches insertion at `0x2a7d210` when full. Growth doubles
capacity and copies the prefix and suffix forward through `0x2a7d340`,
`0x2a7d430` and `0x2a7d460`. Insertion within spare capacity instead
moves records right through `0x2a7d2f0`, `0x2a7d3d0`, `0x2a7d3e0`
and `0x2a7d3f0`. The latter path is tested directly. Normal append never
uses it. The simulator uses C++ pointers and owned storage in place of
native iterator wrappers and the game allocator. The reverse move models
only the writes observed by its caller. Capacity overflow on insertion is
a local error. Tests with 13 types exercise two expansions. The archived
catalog has five types and leaves the buffer inline.

## Archived observations

`tests/GameCore/Player/Culture/Policies.cpp` checks selected fields from two player 0 captures under `c6-re/artifacts`. Both gameplay catalogs have SHA-256 `c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e`. Player stream byte offsets 31438 and 32142 start the two changing 140-entry policy flag arrays. Slot data at 33550 includes policy hashes and signed slot types. The two flag arrays change together in the first case and diverge in the second.

- `linux-small-city-government/frozen-5e6b0ca9/source/artifacts/native-small-city-government-1/action`, identified by `government-native-91022.json`. Discipline and Urban Planning occupy Chiefdom slots 0 and 1. First-use Autocracy retains both, adds two empty wildcards and records usage 1, tier index 0 and adoption turn 4. The fixture supplies the resolved Founding Fathers arguments and applies the diplomatic-to-wildcard replacement before Chiefdom. The Democracy query fails. The before, intermediate and after random streams have identical SHA-256 `ec481933e71f5ef33749221c5f9413fa3a725e37ec57c96c0bfc4e57153be094`.
- `linux-policy-obsolescence/native-1/action`, identified by `policy-obsolescence-native-1.json`. Between `policy-filled` and `progression-round-4`, civic 26 becomes owned, Urban Planning leaves slot 1, and Discipline remains. Both enactment flags persist. The test supplies the relevant acquisition and successor rule for Rationalism, policy 53.

## Limits

No engine was run. Other checks derive from instructions. The policy tests cover selected state independently of round processing. The separate command tests check the three archived packets and their selected effects. These routines draw no random numbers. Signal observers synchronously inspect state and receive the affected ID. Assignment, clearing and adoption can send reports to a player-bound sink. The optional anarchy signal receives the target, previous government and duration before the adoption turn write. Modifier dispatch, yields and other subscriber effects remain external. Culture activation handles anarchy expiration.

The model assumes aligned definition arrays and valid references. It rejects invalid assignment indexes safely. The multi-slot effect assumes aligned argument arrays. A missing amount is a local bounds error.
