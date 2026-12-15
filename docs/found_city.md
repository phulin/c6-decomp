# Settler founding on Linux XP2

[Function records](functions/found_city.tsv) link each address to its
implementation, direct tests and input requirements.

[City state](city_state.md) covers the live record, component access,
city and building yield queries, reports and modifier updates.

## Using the operation

Bind a `GameCore::City::Placement` to [starting grants](starting_grants.md) and a
[religion manager](religion.md) for the same map. Register a
`GameCore::Unit::Operations::FoundCity` instance in `Simulation::SkipTurn::Context::handlers` under
the runtime operation index. The definition hash is 0x5733ac6c. Use the
same unit ID for the roster's operations and movement unit. The existing
[operation manager](skip_turn.md) handles queue insertion, script vetoes,
activity and timers. The handler reads owner and type from the starting
roster and moves from the movement component.

* Size `plots` to the map and provide current landmass IDs, continent
  indices, terrain flags, owners, districts, city attributes, improvements
  and features. Keep movement and placement queries consistent with those
  plots. Supply feature definitions, eligible unit indices, the city center
  district index, capital flags in building definition order, the current
  game era and optional building statistics. The era table uses the index of
  the configured start era. Civilization levels use hashes.
* Supply the initializer's player lists, starting tiles by civilization
  level and any player modifiers, influence or settlement restrictions.
  The world owns each city's population, workers, buildings, queue,
  culture, identity and religion. The initializer retains city order and
  capital location. Bind the new records to the religion manager's borrowed
  city lists and optional identity context as they change. Set automatic spread on each
  eligible religion record.
* The required `workers` query returns [worker inputs](growth.md) in
  stable city index order starting with the center. Refresh current plot
  ownership and yields on each call. `BindPlotYields` installs a live
  [border query](city_turn.md#border-choice-and-randomness) in `buyable`
  for acquisitions beyond the first ring. An explicit callback takes
  precedence. Bind before placement so `SetOwner` updates both the map
  owner and the purchasing city. Bind [city names](#city-names) before
  creation. The host can apply further effects synchronously in `dispatch`.
  Keep the active objects valid during each call.
* Use `Record::turn` with [city activation](city_turn.md), its own
  buildings for production and the starting-era fields in `Record::growth`
  alongside live building, food, housing and amenity sources. Production
  and worker queries still need the appropriate definition tables.

## City names

The [game name manager](../include/GameCore/Game/NameManager.hpp) occupies
slot 17. Set `state.transfers` and `state.names` before creating components.
The manager borrows the transfer world's city placement and the name catalog.
City creation looks up the initialized manager in the game registry.
`Simulation::Components::LoadNameCatalog` reads an immutable gameplay database through
`Simulation::Rules::Catalog`. It uses rowid order for civilizations, continents and
leader links. Supply the actual definition order separately if it differs.

City creation marks explicit names before placement, including on placement
failure. A new capital first tries the leader's key, then the civilization's
first key if the leader's key is empty. A used key sends the request to the
ordinary candidate pool. Empty keys never test as used. With continent rows,
the manager appends matching local rows, generic rows and then all matching
civilization rows. Equal text can occupy multiple slots because XP2 compares
slot addresses. It filters used names before applying the civilization's
depth limit. A nonempty weighted pool consumes one gameplay draw, even for
one name. When the pool fails, the manager checks the continent, civilizations
absent from the ever-alive major list and finally the full list in order.

The [direct checks](../tests/GameCore/Game/NameManager.cpp) use synthetic inputs.
The [archive check](../tests/game_name_manager.py) loads the Linux second-city
catalog and the gameplay RNG state recorded before the operation. It compares
Washington and Baltimore with the keys in the player streams. Assuming naming
draws first, call 604 selects Baltimore. The recording ends at call 610, so
the naming boundary is inferred and the remaining six draws are outside
this comparison. These checks do not run the live engine.
Rename and destruction callers must handle any name releases explicitly.

## Unit names

The same manager loads non-null pairs from `UnitNames` in ID order and
sorts them by unsigned name type hash. XP2's ASL partition at `0x2a011c0`
moves equal hashes, so stable sorting the entire catalog changes the name
selected by a given draw. The [checks](../tests/GameCore/Game/NameManager.cpp)
use synthetic draws over the archived catalog for a Scout and a Rock Band.
Their resulting keys are regression expectations from the reconstruction.
The recording has no unit naming comparison.

`GenerateUnitName` resolves the live unit type, then draws the prefix and
suffix in that order. Each nonempty 16-bit range costs one draw. Missing
parts leave the output untouched. Unit names may repeat and never reserve
city keys. The output retains the nested localization expression.

`NameUnnamedVeteran` handles the shared naming step in Military activation
(`0x2149fb4`) and Homeland tourism processing (`0x2138bd2`). Call it after
eligibility checks. It skips existing names, uses the game RNG and publishes
the new name through the experience view. The unit experience stream keeps
the expression across saves. Both AI callers remain pending, including their
priority and candidate selection. See the [function records](functions/game_name_manager.tsv).

## Territory and capture effects

The [effects](../include/GameEffects/Effects/CityFounding.hpp) read EffectParameters through ArgumentProcessor.
AdjustDisableSettling writes Disabled, default false, to the player's
unit manager. Removal writes its inverse. FoundCity checks that same flag.
AdjustBorderExpansion takes the whole part of signed Q8 Amount by arithmetic
right shift. Growth of stored border culture uses the resulting percentage.
NoCultureBorderExpansion writes a single boolean. Removal clears it even
after multiple applications.

Two permanent effects return false after acting and have no removal.
GrantPlot uses the unit's map position and the [nearest city](harvest.md)
lookup with owning-city preference. It calls AnnexPlot directly, including
for an already claimed plot. The unit roster supplies the live map, which binds
the builder, founding state and worker inputs. AdjustCityReligionOnCapture sets the unit's
dominance flag from Enable, default false. The [transfer](city_transfer.md)
scan reads that flag even for a neighboring third player's unit.

The [founding](../tests/GameCore/City/Founding.cpp), [plot grant](../tests/GameCore/Unit/Operations/HarvestResource.cpp)
and [capture](../tests/GameCore/City/Transfer.cpp) cases use synthetic data and
the pinned XP2 disassembly. They do not compare an engine run. Argument
resolution, modifier dispatch and external subscribers remain supplied.

## Control flow

The pinned Linux XP2 library and the local call inventory identify
0x2d9e1a0 and 0x2d9e2b0 as the operation's eligibility and start handlers.
The former checks the settlement restriction, unit definition, positive
remaining moves and a plot even for visible-only queries. Those queries
skip placement. Success can write a removable feature index under
0x947248c1. Placement checks passability, feature settlement, districts,
ownership and water. The rules lookup at 0x2bd57d0 returns the first
nearby city's owning ID. Placement at 0x28bda20 repeats the scan, so even
a city plot lacking an owning ID can block settlement. A different
landmass exempts only the outer ring, regardless of continent.

Start removes a removable feature, reports the operation and samples the
owner's majority religion before creation. A first city can become the
original capital only if the previous one is absent across all ever-alive
players. The city already counts toward the owner's total when placement
at 0x28bd1c0 selects population, housing and amenities. Off-continent
population needs two distinct known continents. The center district must
exist before the population change and its citizen and religion updates.
Bind the queue's district production at initialization to use its placement
sites or setter and the live district list. A missing district after a
successful placement call still fails the location check. Without district
production, supply the ordinary center type. Bind the terrain builder and
appeal instance for feature and adjacent-plot side effects.

Of the six founding hooks in placement, growth, buildings, queue and turn
manager immediately return. Culture visits every eligible first-ring plot,
including when its budget has reached zero. Each unfilled tile then gives
one attempt through `GameCore::City::Culture::GetNextBuyablePlot`. A nonempty candidate
list consumes a gameplay draw even with one candidate. Annexation changes
ownership, reallocates workers, signals, then adjusts the previous city's
count and workers. The citizen hook adds the center worker. Starting
buildings precede the final assignment. The cost pass at 0x2ae17a0
recomputes each district in definition order. For later starts, populate
`Era::buildings` and configure the building and district production tables.
The initializer visits all eras through the selected chronology in
definition order. It checks district replacements, handicap, minor status
and construction eligibility before creating each eligible building at
100 percent. Loading and transfer skip these grants. A capital receives
every capital building directly through the queue, without substitution or
salvage. Supply the live building definitions and completion bindings, or
the ordinary capital flags for a fresh city.

The minimum-distance visitor reports each plot outside the new city's
ownership. Final assignment precedes the local visibility report, center
expulsion and final placement report. Creation signals precede home
continent tracking, capital status, palace grants, loyalty and the
production check. After creation, the operation checks the majority religion’s
`IsAutoSpreadsToNewCities()` flag at 0x2d9e4e9. When enabled, it applies
twice the pressure needed for a majority.

At 0x2894390 the initializer resets population, yield lists, terrain effects,
unit creation modifiers and defenses. The member names in the archive
constructor at 0x2892010 identify the fields. The yield cache reset at
0x2891fc0 uses the number of yield definitions. Bind plot rules before
creation for the optional `Record::yields` view. Supply its plot order and
districts before querying yields. The transfer manager supplies the recent
conquest and rebellion fields. The pre-occupation owner starts as the new
owner, even when the original owner differs. Bind `create_city_build_ai`
to supply the optional initialized component ID. Without a provider the
presence flag remains as configured. The founding turn falls back to the
game turn only for negative inputs, then the 64 penalty entries clear.
Building and queue sizing and the religion parent binding belong to fresh
record setup. Reinitialization preserves progress in these components.

City slots are allocated in blocks of eight. Removal returns a slot to
the head of the free list. Creation advances a wrapping generation counter,
and city order follows slot indices. The stored owning city ID can have
different generation bits from the live city returned by slot lookup.
A failed placement consumes a generation and releases its slot. At
0x2a59103 the failure branch calls city destruction in transfer mode.
A failure before acquiring the center preserves the original plot. After
acquisition, placement removal clears the failed city's holdings, including
their sight and yield effects. The [transfer manager](city_transfer.md)
binds itself during `RefreshViews`. Keep it alive while the founding world
uses its borrowed views. Without a transfer manager, the same placement
removal runs locally before releasing the slot.

Start reports a removable feature before clearing it, reports coordinates
for the owner's observer or observer 1000, and sends the operation start.
Even if creation returns null, Start reports the unit, location and local
visibility, reports consumption, calls delayed destruction and sets
the action flag. An ordinary Settler leaves the map immediately and
retains its roster and formation entries. Later disposal through
[unit lifetime](unit_lifetime.md) invalidates those references. Supply
the processing boundary after releasing the operation manager and any
formation references.

`World::Remove` drops occupancy before withdrawing the cached sight
footprint. It then invalidates the unit location and emits the unit
removal report. A city on the old tile gets the city report, otherwise
a district gets the district report. Repeated removal has no effect.

`World::RemoveUnit` refreshes attributes even when the last unit leaves.
Bind `grants.formations->report` to receive split event 0x45b4e4f8 after
the signal. Its partner is valid only for a sole remaining unit. The
second pass issues 0xcc1b6864 for each scanned ID that still resolves to a
unit in a formation, even if the requested ID was absent. The loop at
0x293c630 retains its original end. Erase at 0x293e5e0 shifts the suffix
and the unsigned destructor at 0x29446c0 returns immediately. Removing
the first of three members thus reports the last member twice. The test
uses a synthetic group and checks both the scan and the actual survivors.

## Plot ownership

Founding and [gold purchases](purchase.md) share the city's owning and
working IDs, terrain, base domain mask and yield effect. CityHexspace
generates the axial offsets in increasing ring order, starting at the
positive row corner. It preserves indices for positions outside the map.
Use the landmass sizes for coastal checks. Sea is valid on water and in
cities with passable water of at least one tile next to them. The mask
also permits air and hover, and permits land on dry plots. This is the
base pass before district-specific effects.

Both closest-plot searches reject invalid targets. For valid targets they
scan all 37 city indices, skip clipped positions and keep the first plot at the shortest
[map distance](geometry.md). `FindClosestCityPlot` checks the live owner in
the supplied plot yield rules. Plots belonging to another city of the same
player qualify. Bind the rules with `World::BindPlotYields` so ownership
changes made by `SetOwner` reach the search.
`EditClosestCityPlot` visits every resolved plot through the appeal map edit
hook, including unowned and foreign land, even after finding an exact match.
The returned handle identifies the plot in the same map and its mutable
state lives in the parallel plot records.

These searches have direct [synthetic tests](../tests/GameCore/Rules/Appeal/Instance.cpp). The
pinned XP2 module showed no direct call, jump or relocation to either
search. Their use by higher-level gameplay remains unverified.

A player change removes sight from the plot and six neighbors in direction
order before the ownership report and signal. The new owner gains sight
afterward. A same-player city change leaves sight alone. Bind the manager
through `grants.game.visibility` for both territory and improvement sight.
The `visibility` callback remains available without a manager. The grant
roster provides player validity. Attribute handle zero denotes an
unallocated plot. Use `EditCityAttributes` to allocate a 16-bit handle,
and `RestoreValidDomainData` to rebuild masks on allocated plots. Attribute
release destroys the associated yield subject before recycling the handle.
These are logical slots with data kept on the plot. A caller loading raw
plot fields must also establish the corresponding handle.

Annexation destroys a foreign improvement through the builder. If the
definition permits capture it then constructs the same type under the
new owner. The two operations trigger separate builder effects. Occupied
plots receive expulsion options before improvement activation. The annex
failure handler returns action one for air units and requests a notification.
The new city's report and signal precede the previous city's worker
reallocation and report. Supply the placement executor through `expel`.

## Plot yield modifiers

Include `GameEffects/Effects/CityFounding.hpp` and use `World::BindPlotYields` with
the same map and yield rules used for workers and improvements. Keep the world alive while the rules, active
collections and plot subjects refer to it. The first call to `PlotModifiers()`
binds the game's current modifier system. Set `PlotModifiers().system`
explicitly if the game supplies its system later. Initialize `CityPlotYields`,
`PlayerPlotYields` or `SinglePlotYields` with the modifier owner. These
collections read the corresponding interface unless given an explicit resolver.
Each collection
enumerates existing objects and subscribes to subsequent additions.
The city and player tests read current ownership. On unowned plots,
the improvement owner supplies the player. The single-plot initializer
retains index zero if the owner lacks a plot interface.

`AdjustPlotYield::Initialize` takes the resolved Q8 amount and yield index
ranges. It converts amounts with a signed right shift and accepts one
amount for all yields or one per yield. `Bind()` returns the apply and
remove callbacks for a dynamic modifier. Duplicate yield entries accumulate
on the first matching row and a zero result leaves that row in place.

Use `PlotModifiers().GetModifiers(handle)` for an ordered copy of the affecting
modifier references. A missing handle returns an empty list. A matching handle
requires a bound modifier system. Holding a copy can postpone effect cleanup
until the last reference is released.

The three plot yield collections borrow the native registry pointer. In the
simulator, a collection can outlive its placement. A separate shared owner
keeps the signal alive through message handle cleanup. Reinitialization
unsubscribes and releases that owner even if the new target is invalid.
This does not extend the lifetime of the placement, city or map.

`GetPlotYields(handle)` borrows the subject’s data. Its `GetCity()` returns
the city supplied when the subject was added. The subject’s city interface
resolves the current purchasing city instead. The data borrows a plot from
the live map. In geometry-only scenarios, the subject still resolves its plot
by index and the data has no terrain-backed plot.

The new subject is visible to listeners before the old subject is removed.
The new handle becomes the plot's yield source after removal. Changing the
working city is separate. Preview queries for an improvement use a temporary
subject with the override and leave the plot's normal source intact.
Removal erases the ordered entry before notifying the modifier system. Its
temporary-subject path drops tracking without reversing the discarded data.

## Evidence and limits

* The archived capital is under
  `c6-re/artifacts/linux-small-found-city/frozen-37ac623/source/artifacts/native-small-found-city-1`.
  The phase 1 and 4 actor fields, component lists and formation record
  show owner 0's Settler 65536 at (18, 11) becoming delayed-dead at
  (-9999, -9999). Activity changes to 0x490cc8e1 and timer to 1. The
  formation stays at (18, 11) and moves remain 512 raw. The game sync
  stream stays at seed 3017048674, 601 calls, zero resets and locks,
  synchronous byte 1. The test injects the starting RNG state. The
  archived gameplay database supplies Ancient values, six starting
  tiles and minimum range three. The v51 city header at byte 747 in
  `action/after-player-0-0.bin` gives ID 65536, location, population
  one, both capital flags and transfer hash 0x61723064.
* In `c6-re/artifacts/linux-second-city/native-1/action` the setup gives
  Settler 196610 and destination (16, 7). The corresponding city header
  at byte 19364 gives ID 131073, population one and both capital flags
  clear. The later component list retains only Warrior 131073 and its
  formation for owner 0. The test injects location and cleanup timing.
  It separately exercises synthetic feature removal and religion spread.
* Other tests use synthetic rules, placement failures, landmasses,
  workers, influence, terrain and activation inputs. The opening and
  second-city checks compare selected fields only. No full snapshot,
  map generation or live engine comparison ran.
* The supplied `c6-re/docs/linux-city-district-state.md` and the pinned
  ELF establish city slot semantics and sparse map attributes. Checks of
  0x27bb6e0 and 0x27bb7d0 establish the sparse free-list order. Disassembly
  at 0x23f1840, 0x23f1970 and the three collection initializers establishes
  modifier dispatch. The focused synthetic tests cover capture, visibility
  and reporting order, slot reuse, grants, activation, previews and removal.
* City destruction and placement removal have
  the limits documented for city transfer. Supply expulsion execution,
  notification delivery, naming data, AI hooks,
  external rules and modifiers. District completion uses a direct state
  change and a supplied callback. Terrain and builder behavior depends on
  their respective bindings. The simulator does not model allocation
  failure, native event serialization or RNG effects in missing subscribers.

## Orders and archive notifications

The typed Found City request at `0x2d9e6f0` resolves hash `0x5733ac6c`
through the live registry. The incoming UnitID is unused. Only the runtime
type and parameter handle change on success. The opening check submits this
request to the settler's manager. At `0x2d9e448` Start constructs an invalid
placement and then assigns the settler's coordinates. The coordinate overload
at `0x2a59720` copies any placement input before overriding both coordinates
and clearing the transfer argument.

City Manager CreateCity at `0x28bc470` is a full archive notification.
It uses CreateAt on the same recycled city roster as founding. The executable's
FAutoArchive::load at `0x3c45a9a` reads the inner header (`0x3c451aa`) and
walks the registered variables. CityStream::LoadArchive follows the 73
registrations in the city constructor and reuses individual component codecs.
The ordinary versioned city save has a different order. Cultural identity
has an independent archive. PostAutoArchiveCreate sets the component ID from
the loaded owner and object ID. The outer key selects a low-16-bit slot.
The first registered variable supplies the full city ID, which can change
without moving the city, its Great Work storage or its independent AI.
DestroyCity at `0x28bc500` calls EditCity and Cities::Find. At `0x2a5cc9c`
the lookup excludes UINT32_MAX and then selects the low slot. Destruction
uses the current occupant in transfer mode.

The archive check uses synthetic bytes and checks alignment, state, repeated
loads, roster ownership and AI component relinking. The host checks that the
owner and low slot match. A truncated stream releases a new slot. Existing
slots retain their published key but can have partially applied fields.
Native synchronization and presentation remain outside this check. See the [archive records](functions/city_archive.tsv).

### District archive notifications

`Context::Instance::RegisterAutoArchiveTypes` registers the two
[District::Instance callbacks](functions/district_archive.tsv) at
`0x290d19b` and `0x290d1a2`. Create resolves the player from the outer ID.
`CreateAt` at `0x2ae12a0` jumps to `AddAt`, which reuses a nonempty
low-16-bit slot at `0x2ae3fa7` regardless of generation. The constructor at
`0x291d4b0` registers 29 fields. They include the appeal rows omitted from
ordinary district saves and a vector of signed Q8 points in class order.
Placement binds 13 variables to shared identity, combat, cost, completion,
appeal and pillage fields. The remaining 16 use the instance auto variables.
The executable reads the inner header at `0x3c451aa` and iterates the
registered variables at `0x3c45ad0`. Neither this loop nor the callback
shows a rollback. The behavior of the underlying stream on a short read
has not been compared live.

The synthetic check in `tests/Serialization/DistrictStream.cpp` exercises
an occupied reload, a generation and plot change with the same instance,
destruction through the old slot ID and a truncated payload. Reads apply
incrementally and a short payload throws. Fresh placements need an existing
owned plot for the yield view, so allocation follows the inner header, ID and
location. A failure before those fields leaves no new slot. The host rejects
foreign or missing plots, occupied destinations and inconsistent slot numbers.
XP2 allocates before loading and performs no such checks in this callback.
Native synchronization registration and visual replay remain external.

Destroy returns false for a missing district. XP2 calls the district destructor
at `0x2ae41e4` before clearing the occupied pointer. The simulator unlinks
borrowed views and closes the archive while the slot is occupied. Placement
storage is reclaimed after the player removes the slot. The owning city's
serialized district ID list is independent. No razing or production events fire.
