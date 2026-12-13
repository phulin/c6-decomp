# Unit combat and movement modifiers

[Function records](functions/unit_modifiers.tsv) cover 72 state methods, 34
effects with three methods each, and three combat strength queries. The
[direct tests](../tests/unit_modifiers.cpp) use synthetic units and effects.

## Shared state

The existing gameplay views own the modifier values. Bind a
`combat::CombatModifiers` to a ranged actor and the raid and pillage records
for that **same unit**. The actor supplies its maintenance, turn, health and
movement records. Reset at `0x2c2c000` clears the combat amounts and flags
across these records and sets the captured unit type to −1. This includes
the extra attack count and the direct loyalty damage held by the mover.
The unit keeps its health, remaining moves, current attacks and other abilities.

`movement::Unit::ResetMovementModifiers` at `0x2c2c050` clears five integers
and six flags. The numeric amounts, jump range and paradrop flag live on
`MovementModifiers`. Existing movement, formation and combat callers share
the other flags on the unit. The reset preserves the resolved embarked,
diplomatic, territory and plot inputs used by `GetMaxMoves`.

## Effect behavior

The caller resolves the argument values and binds a valid unit. Numeric
arguments default to zero. `FixedPointT<8>::AsInt` at `0x1fccdb0` shifts
signed Q8 right by eight, so −257 converts to −2. Applying adds the amount.
Removing adds its 32-bit negation. Each addition wraps before any clamp.

| Field | Adjustment |
|---|---|
| Extra moves, attack count, strength and resistance counters | Signed 32-bit sum |
| Clear terrain, friendly and enemy territory start movement | Floor at zero |
| Strength reduction for damage, higher and per-level diplomatic visibility | Clamp to 0–100 |
| Combat strength type | Exact RANGED, BOMBARD and ANTIAIR select those fields. MELEE and unknown strings use melee. |
| Diplomatic visibility | DeltaWithOpponent selects the higher visibility field. The default selects the per-level field. |

Boolean effects apply the supplied value and write its inverse on removal.
NoReduction defaults to true. The other new flags default to false. Clamping
and flag assignment mean that removing an effect can leave the unit in a
different state than before application. The leaf calls consume no RNG.

## Strength queries

`GetNeighborCombatBonus` at `0x26ac8d0` uses a positive modifier and counts
each occurrence of a combat unit around the participant. It excludes the
participant's own owner and ID pair. Other owners, embarked units, aircraft
and repeated occurrences all qualify. With no `MeleeContext::bonus` hook,
the attack and defense paths use this query automatically. A bound hook
supplies the complete result for each requested bonus, including neighbors.

For `Bonus::holy_cities`, call `GetNumberHolyCitiesCombatBonus` with the
owner's created religion and the result of `GetNumHolySitesFollowingReligion(true)`.
For `Bonus::military_policies`, pass the owner's policy rules, enacted cards
and optional SLOT_MILITARY collection index to `GetNumberMilitaryPoliciesCombatBonus`.
The two queries at `0x26ac710` and `0x26acb90` return signed Q8 products.
Negative products still contribute even though the engine only formats
positive preview entries.

## Evidence and limits

The Linux research files `evidence/linux/unit-modifier-effects-source.json`,
`unit-movement-query-abi.json` and `unit-turn-upkeep.json` in the supplied
research workspace identify the movement amount, query and attack count
boundaries. The remaining state, branches, call targets and selector tables
were checked against the pinned Linux XP2 library, SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.

Coverage here is static analysis and direct C++ tests. There was no native
engine run for these changes. Subject resolution, dynamic effect attachment,
argument lookup, activation timing and archive bookkeeping remain external.
Callers supplying resolved movement combat strengths or stats snapshots
must refresh those inputs after changing underlying modifiers. Territory,
diplomatic visibility, district and plunder calculations still require the
relevant rule bindings. The tests cover the modifier writes independently
of those consumers.
