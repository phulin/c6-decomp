# Teleport and rebase operations

[Function records](functions/teleport_operations.tsv) cover 54 implemented
addresses and one adapter to the shared unit placement function. The city slot lookup also appears
in the harvest and plot yield modules. The handlers connect to the [unit operation registry](unit_operations.md),
[queue](skip_turn.md), [movement](movement.md) and [rebase manager](improvement_capture.md#rebase-and-relocation).

## Integration

After initializing the registry and before binding unit contexts, call
`Simulation::TeleportOperations::World::Register(registry)`. The world borrows the
terrain and landmass rules, their live builder and city stores, and
`TrainingDistricts`. Keep the plot yield attributes, district keys and player
spans current. City lookup checks the plot's city-center district and owning
city, then the valid player mapping and city roster. The native recycled
container at `0x2a5cc90` uses only the low 16 bits after excluding the
all-ones ID. Each occupied slot must have a single live record.

Supply the owner's `Rebase` manager, per-formation placement rules, movement
services and callbacks. Validation and the ordered layer occupancy query must
see the same map and units. Bind the owner's child and aircraft movement
callbacks for paired units. The formation lookup must resolve any live unit
of that player. After a city transfer splits a formation, `refresh` must
rebind the actor's formation and path cache. Supply `teleport_types` from the
boolean unit property at `0x3f9140c1`. Pass `Simulation::UnitOperations::Results*` to
CanStart for a destination query. A successful list replaces the unsigned plot array at `0x7341ab55`.
Empty lists and explicit targets leave the output unchanged.

The direct water and rebase request helpers preserve existing flags and
directive fields and allocate fresh single-location parameters. The registry
also accepts X and Y arguments for all three handlers.

## Bermuda Triangle

Bind `UnitTeleport` through `Simulation::Modifiers::MakeEffectFactory` with the same
unit resolver and grants as the other unit effects, the ocean handler,
the live pairing table and a lookup for each unit's operation manager.
Supply the modifier definition and the event that applies it. The two
numeric arguments are `MinRange` and `MaxRange`. XP2 converts from signed Q8,
clamps the minimum to zero and the maximum to at least that minimum.
The constructor sets `keep_domain` to true. Initialization leaves it alone.

The effect rejects a unit off water. Paired children and followers of
a multi-unit formation succeed without searching. The center is half
the grid width east and half the grid height north, modulo each dimension
even on a map without vertical wrapping. Both inclusive ring bounds saturate
at the larger of the two half dimensions. The visitor retains up to 37
valid 16-bit plot indices in encounter order, including repeats.

An empty search succeeds without drawing. A nonempty search uses one
gameplay draw even for a single option. The operation manager's vtable
entry at `0x3aff8e8` resolves to `Add`. Insert mode 2 appends the request,
leaving activation to the queue. A failed insertion still consumes the draw.
Removing the modifier leaves orders and positions intact. The effect tests
use synthetic inputs and expected RNG states computed from the XP2 recurrence.
There is no recorded Bermuda Triangle comparison.

## Observed behavior

* **Teleport To** requires an actor on water. Visibility checks stop there.
  Full checks require another water plot that is deep, outside a lake,
  passable and free of features. Placement must return exactly 1 with flags
  0. The friendly count on the unit's layer must be below the global limit.
  Start reports before placing the actor. Only status 1 continues through
  the formation snapshot and then a fresh snapshot of the actor's paired
  children. Other formation members and ordinary children receive option 8.
  Interceptors rebase from their current locations without a notification.
  Start leaves both result flags and remaining movement alone.
* **Teleport To City** accepts traders, Great People and units with the
  resolved property. Full checks require movement and a city origin. Traders
  and spies skip the origin ownership check. An owned city works for any
  eligible domain. Domain 0 can also use an owned district. Validation uses
  flag 1 and the same strict stack limit. Without a target the handler walks
  every alive player's district list in order, retaining duplicates. Start
  splits a multi-unit formation before reporting and placing the actor.
  It finishes movement even on failed placement. Neither start flag changes.
* **ReBase** requires domain 1 and strictly positive Q8 movement even for
  visibility. Destination lists use `GetReBaseLocations`. The explicit
  path separately checks twice the unit's maximum movement, then districts,
  carriers and improvements. It checks district occupation at the target
  and passes the improvement type as the improvement occupation index. It
  omits several filters from the list path, including district completion
  and improvement visibility and pillage. Interception can pass the explicit
  capacity check even for a full base. Start calls `ReBaseUnit`, reports only
  on success and sets removal on every return.

## Evidence and limits

The source is the pinned Linux XP2 image at SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The supplied c6-re archive `artifacts/linux-operation-registry/native-1.json`
at SHA-256 `d8a43667523e9385bfa9ac35594027609b26d7755551c0bab46d226917899901`
records 63 slots. The archive test checks these three positions, reverse
lookups, handler identities and parameter types with synthetic remaining rows.

| Handler | Slot | Hash | Vtable address point | Parameter factory |
|---|---:|---|---|---|
| ReBase | 27 | 0xc124d677 | 0x3b00170 | 0x2da81c0 |
| TeleportTo | 50 | 0xc8ce5dfb | 0x3b01e20 | 0x2db8490 |
| TeleportToCity | 51 | 0x1e5838b9 | 0x3b01f20 | 0x2db8ae0 |

The city vtable address point matches the base class registered at
`0x2d77e8f`. The XP1 variant in the same binary uses the same hash and
adds a check for an active espionage operation after the city-origin gate.
It has a separate registration and test.

Gameplay tests are synthetic. No live engine comparison was run. Tests
cover rejected requests, placement failure, operation flags, movement,
pairing, output arrays, callback order and RNG consumption.
Native entry points expect well-formed parameter and plot pointers. Missing
parameters are treated as invalid coordinates and a missing city origin
fails full admission. `World::SetUnit` uses [shared placement](starting_grants.md#placement-and-roster-queries)
for deployed units with options 0 and 8. It uses the formation's movement
rules for water, city domain and embark access. A bound turn roster moves
with the unit before reports, including aircraft and carriers. The tests
cover embarkation and disembarkation with both movement and health state.
Visibility, siege, diplomacy and other listeners need live bindings.
Formation creation remains partial.
