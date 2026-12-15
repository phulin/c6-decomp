# Unit combat and movement modifiers

[Function records](functions/unit_modifiers.tsv) cover 72 state methods, 34
effects with three methods each, and three combat strength queries. The
[state checks](../tests/GameCore/Unit/CombatModifiers.cpp) and
[effect checks](../tests/GameEffects/Effects/UnitCombat.cpp) use synthetic units and effects.

## Shared state

The existing gameplay views own the modifier values. Bind a
`GameCore::Unit::CombatModifiers` to a ranged actor and the raid and pillage records
for that **same unit**. The actor supplies its maintenance, turn, health and
movement records. Reset at `0x2c2c000` clears the combat amounts and flags
across these records and sets the captured unit type to −1. This includes
the extra attack count and the direct loyalty damage held by the mover.
The unit keeps its health, remaining moves, current attacks and other abilities.

`Simulation::Movement::Unit::ResetMovementModifiers` at `0x2c2c050` clears five integers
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

For `Bonus::holy_cities`, pass the [religion manager](religion.md) and
ever-alive players' religion components in manager order to
`GetNumberHolyCitiesCombatBonus`. The live query at `0x2b83140` checks each
player's holy city by location, even after capture, and counts matching
majorities. It can use the player's majority when no founded type exists.
Combat passes true for founded-only at `0x26ac787`. The alternative overload
accepts a precomputed founded type and count.
For `Bonus::military_policies`, pass the owner's policy rules, enacted cards
and optional SLOT_MILITARY collection index to `GetNumberMilitaryPoliciesCombatBonus`.
The two queries at `0x26ac710` and `0x26acb90` return signed Q8 products.
Negative products still contribute even though the engine only formats
positive preview entries.

## Combat proposals, support and range

The [combat effect records](functions/combat_effects.tsv) cover 49 additional
addresses. The [proposal tests](../tests/GameEffects/Effects/Combat.cpp) bind the
`ProposalBindings::Factory` effects to the live player combat collection.
Supply the owner interface lookups, unit and yield definition indices and
any numeric argument functions. Keep the bindings and game alive through
modifier cleanup. Each factory instance retains the owner object and the
initialized arguments.

* Player, attacker and defender strength add the integer Amount. With a
  nondefault StackPercent and positive count, they also add the truncated
  single-precision power of `StackPercent * 0.01f * Amount` raised to the
  subject's current count for that modifier name. The attacker and defender
  removals use count minus one, skipping the power below two. A missing
  participant rejects that side's adjustment. The district takes precedence
  over the unit. Alliance strength selects the first member when present,
  otherwise the second.
* The player effect at `0x23505f0` writes the stacked amount, the advanced
  start term and any property term in that order. A zero property falls
  through from unit to player to the owner's game interface. Inverse scaling
  divides the Q8 percentage by the number of ever-alive majors before scaling
  the property. Max limits only this term. Each application clears the same
  stored total, including a call with an unsupported subject. Removal at
  `0x23508d0` subtracts that last total and retains it.
* Capture removal inverts the flag and writes the configured type again.
  Yield application appends one entry to the owner's side and returns false.
  Its removal returns false and leaves the entries in order. The existing
  [modifier manager](modifiers.md) retains the affected-object bookkeeping.

The city support effect resolves the saved building index against the current
owner on **both** application and removal. Bind the owner's building manager
in `Simulation::CityTransfer::World::city_rules`. Training reads the updated signed
16-bit limit. Range changes reach the roster unit read by the ranged actor.
Class-specific wall grants use the actor's existing byte counters. District
damage reads the live player unit manager's class counts when initialized,
falling back to the supplied `PlayerWalls` vector for standalone inputs.

The supplied Linux `player-strength-modifier-source.json` records the arithmetic
and eight initialized effects. The tests use those amounts on synthetic
proposals. The capture contains no application or removal results. The
remaining branches and call sites were traced in the same pinned library.
Native power rounding has no direct comparison. Tests use valid player
owners for capture and nonzero divisors for inverse scaling. The unit
[property accessors](functions/unit_state.tsv) share a typed gameplay map.
Archive dirty tracking and mirroring older dedicated levy and lifespan
fields into that map remain outside these accessors.

## Evidence and limits

The Linux research files `evidence/linux/unit-modifier-effects-source.json`,
`unit-movement-query-abi.json` and `unit-turn-upkeep.json` in the supplied
research workspace identify the movement amount, query and attack count
boundaries. The remaining state, branches, call targets and selector tables
were checked against the pinned Linux XP2 library, SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.

Coverage here is static analysis and direct C++ tests. There was no native
engine run for these changes. The host still supplies subject resolution,
registration of factories and definition lookups, activation timing and
archive bookkeeping.
Callers supplying resolved movement combat strengths or stats snapshots
must refresh those inputs after changing underlying modifiers. Territory,
diplomatic visibility, district and plunder calculations still require the
relevant rule bindings. The tests cover the modifier writes independently
of those consumers.
