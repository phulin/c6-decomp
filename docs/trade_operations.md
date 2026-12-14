# Trade orders and plunder in Linux XP2

The [function records](functions/trade_operations.tsv) cover 52 additional native addresses. The [trade manager](trade.md) already implements operation update and completion at `0x2da0ae0` and `0x2da0c30`. The handler adapters now call those functions from the live queue.

## Binding

Initialize the [operation registry](unit_operations.md) and [command manager](unit_commands.md), register the other available operations, then call `Simulation::TradeOperations::World::Register(registry, commands)` before binding the operation context. The XP2 handler uses the loaded index of `0x8374d954`. The XP2 command replaces the existing `0x5ea751e8` slot, normally 39. Registration returns the operation registration result. A missing operation definition leaves the command installed.

Keep the world and its borrowed objects alive while either registry or the trade callbacks are in use. Supply matching unit, movement and trade rosters, city records, trade graph, current turn, player relations, Congress state, placement queries and yield definitions. Every live layer 1 target needs a trade component. Use the same map and player identities across managers. Trade city centers represent the working city at each origin, and the city vector follows alive player and city iteration order. Set the trade manager's gold index, dense yield count, base duration and non-gold conversion weight from the rules.

When no placement effect is bound, registration supplies `StartingGrants::Set` with validation disabled for a single trader. Supply a full placement effect for exceptional movement or multi-unit placement. It must update the live roster, formation position and trade component. The queue adapter finishes formation movement after placement and before road and ownership changes. Cancellation uses the existing relocation and optional reset effects. Registration also connects an unbound yield grant to `StartingGrants::GrantYield`. The plunder modifier defaults to zero. The host supplies notification delivery, signal subscribers, [trade search inputs](trade.md), movement restoration, update opportunities and final destruction of units marked for delayed death.

## Make Trade Route

The typed request helper takes origin, destination and a resolved resource index. For decoded arguments, the usual X and Y pair sets the destination. Keys `0x24704b93` and `0x3d6b7ad2` set the origin. Resource key `0xf6ddb036` accepts an index or hash. An absent or unresolved value becomes −1. Incomplete coordinate pairs become invalid.

Admission requires a trader definition and movement. A second request fails when a route is at the front, but the actual front node can start. Preview stops there. A specific destination uses the unit's live location for the origin. The stored origin is used later by update, completion and cancellation. An unspecified destination searches eligible cities outside barbarian rosters. The search at `0x2c08270` returns true only on the early exit with no output vector. The collecting branch appends plot indices and returns false after traversal at `0x2c08484`. The optional results path in `CanStart` therefore leaves the targets array untouched. Mode 2 in the supplied scalar map requests the early exit. HoldCycling passes an empty result map, so it takes the collecting branch and fails this check even when eligible cities exist.

Start invokes the existing route manager. XP2 then adds the destination player's trade-to favor and, for a minor with a bonus type, the origin player's corresponding Congress bonus. A positive sum changes the unit owner's favor with reason −1. The start event and action flag follow. These steps still run if the route manager's internal recheck refuses the start after both cities resolved. Deactivation cancels only a matching trader's directed route and finishes unit movement even for a stale operation.

## Plunder Trade Route

Preview requires an eligible combat unit and a foreign component ID on layer 1. Full admission resolves those IDs and checks war and immunity for the plot's domain. The XP2 command allows an embarked unit with the combat modifier. Positive anyone-plunder favor on the target owner bypasses both war and immunity. Rejected requests retain separate war and immunity localization keys. Execution walks a copy of the ordered layer IDs because delayed destruction removes occupants immediately. It reads the target's favor again after destruction and applies it with reason 7 on the bypass branch.

An active route is removed before its origin and destination yields are recomputed. Gold has weight one. All other yields use the supplied whole-number weight. The Q8 total is multiplied by half the speed-adjusted base duration, with integer division before multiplication. Cleanup skips relocation. Notification and plunder signal precede the award. Inactive traders also award the minimum. XP2 floors to whole gold, enforces 50, applies a positive percentage modifier and floors again before granting gold.

## Evidence and limits

The investigation used the pinned Linux XP2 library, the local dispatch and function inventories, and `/home/phulin/c6-re/evidence/linux/trade-route-initiation-source.json`. The original setup in `/home/phulin/c6-re/artifacts/linux-trade-lifecycle/native-2/action/trade-route-setup.json` reports successful admission. The adjacent `trade-lifecycle.jsonl` supplies 25 observations of trader 262147. The queue test checks the original coordinates and pending status through turn 25. Idle activation computes the five-node path from the archived endpoints on fully revealed synthetic open land with a range of eight. The test supplies one unit of movement per update and no new movement on turn 2. The setup, city IDs and other world inputs are synthetic.

Other tests cover the handlers, rejection cases, callback order, treasury, favor, membership and unchanged gameplay RNG call counts with synthetic data. No live engine run, plunder capture or native RNG comparison was used. Camera and visibility-only presentation reports, localization rendering, wire serialization and exceptional placement remain outside these checks.
