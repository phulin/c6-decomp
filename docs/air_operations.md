# Air attack orders

[Function records](functions/air_operations.tsv) cover the Linux XP2 handler, conventional attacks and air payload dispatch. No archived air order was found in the Linux combat research, and these checks have no live native comparison. Call order, branches, constants and parameter types come from the pinned Linux XP2 disassembly and stock gameplay GlobalParameters.

## Inputs

Hash `0x1f633b1e` resolves through the loaded definitions.

* The placement plot needs the district type when a district is present. Air pillage invokes the existing improvement, building and district managers and signal. It grants no ordinary pillage plunder.
* Support ranking uses the live [patrol](deploy_operations.md) search and defense modifiers. A comparison without a proposal uses an invalid result location. During proposals the modifier callback sees the current pair and physical combat type.

## Order and effects

Explicit targets need range, player visibility and the attack test. Neighbor iteration filters candidates through district, layer-zero occupant or empty plot rules, then marks legality separately.

Support rolls damage to the attacker, damage to the interceptor, then damage to the attacker from anti-air. Existing wounds contribute to the attack modifier. The primary strike also includes the wound reduction for damage accumulated through support. A unit strike rolls against the defender, then returns damage for fighters or positive anti-air strength. An air defender selects melee for the proposal. A district strike rolls garrison before walls and applies walls first. Location generation tests remaining health after support against 50 percent or 1 percent with advanced pillaging. A location can thus consume an attack without pillaging.

Unit resolution changes defender health, attacker health and interceptor health in that order. The interceptor damage call passes its own owner. The game records anti-air XP but these resolvers do not award it. Unit strikes finish formation movement before the common attack counter and movement logic. District and location strikes use the common accounting alone.

## Payloads and support

A unit attacker is required. The primary defender receives no direct strike, XP or notification from the location resolver. The result keeps its original members. For an unspecified combat type, the support search infers the type without storing it. An invalid target falls back to the defender member’s stored coordinate. ICBM combat skips the interceptor search for a district or location but still checks anti-air. With a unit defender it searches both support slots and excludes the defender.

A positive count for ability hash `0x14a05859` also qualifies. Deployment checks the same stock health thresholds as air pillaging. The location generator returns success even when the status records rejection or interception.

Resolution applies support damage and reports before dispatching the payload. A deployed payload calls `World::detonate_wmd` with owner, type and location. Its return value does not control cleanup. Interception calls `World::change_weapon_count` with the owner, type and a delta of −1. Other statuses skip both calls. A separately set pillage flag is processed after these calls, then attacker XP and queue cleanup follow.

## Support outcomes

The unit, district and location resolvers determine lethal damage before calling health subscribers. Each compares cumulative damage against the attacker's current maximum, starting with existing damage. The interceptor receives its own health change and XP, followed by the joint-war XP call. Its death takes precedence over an attacker loss in that exchange. A lethal support hit suppresses later support and primary unit reports. The resolvers still reach their own XP and cleanup steps.

The five outcome functions at `0x28dbaf0` through `0x28dc670` use the actors already bound in `Results`. For a lost interceptor the defeat event precedes the governor relic check. For a lost attacker the relic check comes first.

* `unit_defeated` receives event `0x754cbd1b` with victim and victor. `SendUnitDeathNotification` requests notification `0x3f11d594` for the victim's owner at the result location, then dispatches `unit_killed` with victim and opposing unit.
* In multiplayer a nonfatal exchange requests notification `0x1ed7d191` for the support unit's owner at its live location. Anti-air also receives this notice after the attacker's death signal. A victorious interceptor receives no such notice.
* The `interception` and `anti_air` steps still mark nonfatal exchanges.

## Limits

The Air Attack order itself remains conventional. Presentation and preview strings are excluded. The shared physical modifier and experience models retain their documented limits. Supply proposal effects, movement and visibility inputs, joint-war benefits, delayed death, reporting, relocation and other subscribers. The [shared retreat pass](ranged_operations.md#shared-combat-dispatch) checks both support slots and adjusts damage credit.
