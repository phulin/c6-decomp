# Air attack orders

[Function records](functions/air_operations.tsv) cover the Linux XP2 handler, conventional attacks and air payload dispatch. [Direct tests](../tests/c6/ranged_operations/ranged_operations.cpp) use synthetic game state. No archived air order was found in the Linux combat research, and these checks have no live native comparison. Call order, branches, constants and parameter types come from the pinned Linux XP2 disassembly and stock gameplay GlobalParameters.

## Inputs

Pass the [combat world](ranged_operations.md) in `Worlds::ranged` to register both Air Attack and Range Attack. Hash `0x1f633b1e` resolves through the loaded definitions. The test's runtime slot 27 is synthetic. Bind every participant to its live orders, experience and health through `World::actor`. The placement view supplies occupants, district completion, teams and war. The sight manager supplies map tiles and player visibility.

* Set `World::relations` to the diplomatic relations manager for declared friendship, alliances and permanent alliances. An absent binding models no friendly pairs. Supply all living players in the placement team view.
* Pass the [pillage manager](unit_pillage.md) in `Worlds::pillage` to bind `World::air_pillage` for bombers. Without it the registry preserves any existing binding. Its builder and the sight manager must use the same plot yields, map and unit roster. Supply the improvement owner in the founding map, the unit's advanced pillage modifier, player stats, and the first building and cost queries. The placement plot needs the district type when a district is present. Air pillage invokes the existing improvement, building and district managers and signal. It grants no ordinary pillage plunder.
* Set the definition's promotion class in the starting grants, the base anti-air strength and formation on the health record and the nonnegative strength bonus through the actor. Set the actor's ability to target aircraft independently. Support ranking uses the live [patrol](deploy_operations.md) search and defense modifiers. A comparison without a proposal uses an invalid result location. During proposals the modifier callback sees the current pair and physical combat type.

## Order and effects

The visible-only test requires a combat unit in the air domain. Explicit targets need range, player visibility and the attack test. Without a target the full check requires an output map. Neighbor iteration filters candidates through district, layer-zero occupant or empty plot rules, then marks legality separately. An empty result preserves the supplied output. A queued update repeats only the attack test, always sets done, and restores the previous intercept activity unless the attacker is pending death.

The test checks remaining attacks and a complete defensible enemy district first. Unit selection uses flags 8, so a possible war declaration can qualify. Execution selects a defensible enemy district first, then a unit using flags 9 or 25, then the location. It clears defender and interceptor automation. It searches for an interceptor and anti-air unit separately, excluding a primary unit defender and preferring the center before neighbors.

Support rolls damage to the attacker, damage to the interceptor, then damage to the attacker from anti-air. Existing wounds contribute to the attack modifier. The primary strike also includes the wound reduction for damage accumulated through support. A unit strike rolls against the defender, then returns damage for fighters or positive anti-air strength. An air defender selects melee for the proposal. A district strike rolls garrison before walls and applies walls first. Location generation tests remaining health after support against 50 percent or 1 percent with advanced pillaging. A location can thus consume an attack without pillaging.

Unit resolution changes defender health, attacker health and interceptor health in that order. The interceptor damage call passes its own owner. The game records anti-air XP but these resolvers do not award it. Unit strikes finish formation movement before the common attack counter and movement logic. District and location strikes use the common accounting alone.

## Payloads and support

For a supplied air combat result, a WMD type other than `UINT32_MAX` selects the location generator and resolver even when a unit or district occupies the defender slot. A unit attacker is required. The primary defender receives no direct strike, XP or notification from the location resolver. The result keeps its original members. For an unspecified combat type, the support search infers the type without storing it. An invalid target falls back to the defender member’s stored coordinate. ICBM combat skips the interceptor search for a district or location but still checks anti-air. With a unit defender it searches both support slots and excludes the defender.

Bind `World::proposals` for live support effects. Both preview and execution generate one proposal per support unit. The interceptor uses melee and anti-air uses ranged. Location generation records the interceptor exchange and the anti-air damage before testing deployment. Anti-air XP goes into the defender slot and the location resolver leaves it unawarded.

Supply `UnitType::wmd_capable` and the loaded ability rows in the starting grants. A positive count for ability hash `0x14a05859` also qualifies. Deployment checks the same stock health thresholds as air pillaging. The location generator returns success even when the status records rejection or interception. It skips the ordinary pillage test for a payload.

Resolution applies support damage and reports before dispatching the payload. A deployed payload calls `World::detonate_wmd` with owner, type and location. Its return value does not control cleanup. Interception calls `World::change_weapon_count` with the owner, type and a delta of −1. Other statuses skip both calls. Bind the relevant manager before resolution. Missing bindings throw on use. A separately set pillage flag is processed after these calls, then attacker XP and queue cleanup follow.

## Support outcomes

The unit, district and location resolvers determine lethal damage before calling health subscribers. Each compares cumulative damage against the attacker's current maximum, starting with existing damage. The interceptor receives its own health change and XP, followed by the joint-war XP call. Its death takes precedence over an attacker loss in that exchange. A lethal support hit suppresses later support and primary unit reports. The resolvers still reach their own XP and cleanup steps.

The five outcome functions at `0x28dbaf0` through `0x28dc670` use the actors already bound in `Results`. For a lost interceptor the defeat event precedes the governor relic check. For a lost attacker the relic check comes first. Bind `World::religious->actions.relics` to create relics using the victim's live location and the shared gameplay RNG. Without this binding the caller receives the `create_relic` step. The result handlers make no direct RNG draws.

* `unit_defeated` receives event `0x754cbd1b` with victim and victor. `SendUnitDeathNotification` requests notification `0x3f11d594` for the victim's owner at the result location, then dispatches `unit_killed` with victim and opposing unit.
* In multiplayer a nonfatal exchange requests notification `0x1ed7d191` for the support unit's owner at its live location. Anti-air also receives this notice after the attacker's death signal. A victorious interceptor receives no such notice.
* `unit_notification` and `unit_defeated` replace the corresponding `Step` callbacks for air resolution. The `interception` and `anti_air` steps still mark nonfatal exchanges. The direct tests check single-player and hotseat behavior, death attribution, simultaneous losses, XP ordering and a synthetic governor relic draw.

## Limits

The Air Attack order itself remains conventional. WMD orders and non-air ICBM generation and resolution remain external. The air resolver calls supplied detonation and inventory managers. The tests verify their arguments and order using synthetic effects. They do not verify blast effects or stockpile management. Presentation and preview strings are excluded. The shared physical modifier and experience models retain their documented limits. Supply proposal effects, movement and visibility inputs, joint-war benefits, delayed death, reporting, relocation and other subscribers. The [shared retreat pass](ranged_operations.md#shared-combat-dispatch) checks both support slots and adjusts damage credit. Retreat search and post-combat rewards still require bindings. Synthetic coverage includes queued acceptance and rejection, support RNG order, fighter and ground return damage, district damage, pillage thresholds and changes to improvements, buildings and districts.
