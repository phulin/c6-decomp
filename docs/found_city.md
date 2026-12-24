# Settler founding on Linux XP2

## Using the operation

The definition hash is 0x5733ac6c.

* Size `plots` to the map and provide current landmass IDs, continent
  indices, terrain flags, owners, districts, city attributes, improvements
  and features. The era table uses the index of
  the configured start era. Civilization levels use hashes.
* The required `workers` query returns [worker inputs](growth.md) in
  stable city index order starting with the center. Refresh current plot
  ownership and yields on each call.

## City names

City creation looks up the initialized manager in the game registry.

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

## Unit names

The same manager loads non-null pairs from `UnitNames` in ID order and
sorts them by unsigned name type hash. XP2's ASL partition at `0x2a011c0`
moves equal hashes, so stable sorting the entire catalog changes the name
selected by a given draw.
The recording has no unit naming comparison.

`GenerateUnitName` resolves the live unit type, then draws the prefix and
suffix in that order. Each nonempty 16-bit range costs one draw. Missing
parts leave the output untouched. Unit names may repeat and never reserve
city keys. The output retains the nested localization expression.

`NameUnnamedVeteran` handles the shared naming step in Military activation
(`0x2149fb4`) and Homeland tourism processing (`0x2138bd2`). The unit experience stream keeps
the expression across saves. See the [function records](functions/game_name_manager.tsv).

## Territory and capture effects

AdjustDisableSettling writes Disabled, default false, to the player's
unit manager. Removal writes its inverse. FoundCity checks that same flag.
AdjustBorderExpansion takes the whole part of signed Q8 Amount by arithmetic
right shift. Growth of stored border culture uses the resulting percentage.
NoCultureBorderExpansion writes a single boolean. Removal clears it even
after multiple applications.

Two permanent effects return false after acting and have no removal.
GrantPlot uses the unit's map position and the [nearest city](harvest.md)
lookup with owning-city preference. It calls AnnexPlot directly, including
for an already claimed plot. AdjustCityReligionOnCapture sets the unit's
dominance flag from Enable, default false. The [transfer](city_transfer.md)
scan reads that flag even for a neighboring third player's unit.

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
exist before the population change and its citizen and religion updates. A missing district after a
successful placement call still fails the location check.

Culture visits every eligible first-ring plot,
including when its budget has reached zero. Each unfilled tile then gives
one attempt through `GameCore::City::Culture::GetNextBuyablePlot`. A nonempty candidate
list consumes a gameplay draw even with one candidate. Annexation changes
ownership, reallocates workers, signals, then adjusts the previous city's
count and workers. Starting
buildings precede the final assignment. The cost pass at 0x2ae17a0
recomputes each district in definition order.
The initializer visits all eras through the selected chronology in
definition order. It checks district replacements, handicap, minor status
and construction eligibility before creating each eligible building at
100 percent. Loading and transfer skip these grants. A capital receives
every capital building directly through the queue, without substitution or
salvage.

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
0x2891fc0 uses the number of yield definitions. The pre-occupation owner starts as the new
owner, even when the original owner differs. Without a provider the
presence flag remains as configured. The founding turn falls back to the
game turn only for negative inputs, then the 64 penalty entries clear. Reinitialization preserves progress in these components.

City slots are allocated in blocks of eight. Removal returns a slot to
the head of the free list. Creation advances a wrapping generation counter,
and city order follows slot indices. The stored owning city ID can have
different generation bits from the live city returned by slot lookup.
A failed placement consumes a generation and releases its slot. At
0x2a59103 the failure branch calls city destruction in transfer mode.
A failure before acquiring the center preserves the original plot. After
acquisition, placement removal clears the failed city's holdings, including
their sight and yield effects. Without a transfer manager, the same placement
removal runs locally before releasing the slot.

Start reports a removable feature before clearing it, reports coordinates
for the owner's observer or observer 1000, and sends the operation start.
Even if creation returns null, Start reports the unit, location and local
visibility, reports consumption, calls delayed destruction and sets
the action flag. An ordinary Settler leaves the map immediately and
retains its roster and formation entries. Later disposal through
[unit lifetime](unit_lifetime.md) invalidates those references.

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
the first of three members thus reports the last member twice.

## Plot ownership

Founding and [gold purchases](purchase.md) share the city's owning and
working IDs, terrain, base domain mask and yield effect. CityHexspace
generates the axial offsets in increasing ring order, starting at the
positive row corner. It preserves indices for positions outside the map. Sea is valid on water and in
cities with passable water of at least one tile next to them. The mask
also permits air and hover, and permits land on dry plots. This is the
base pass before district-specific effects.

Both closest-plot searches reject invalid targets. For valid targets they
scan all 37 city indices, skip clipped positions and keep the first plot at the shortest
[map distance](geometry.md). Plots belonging to another city of the same
player qualify.
The returned handle identifies the plot in the same map and its mutable
state lives in the parallel plot records.

The pinned XP2 module showed no direct call, jump or relocation to either
search.

A player change removes sight from the plot and six neighbors in direction
order before the ownership report and signal. The new owner gains sight
afterward. A same-player city change leaves sight alone.
The `visibility` callback remains available without a manager. The grant
roster provides player validity. Attribute handle zero denotes an
unallocated plot. Attribute
release destroys the associated yield subject before recycling the handle.
These are logical slots with data kept on the plot. A caller loading raw
plot fields must also establish the corresponding handle.

Annexation destroys a foreign improvement through the builder. If the
definition permits capture it then constructs the same type under the
new owner. The two operations trigger separate builder effects. Occupied
plots receive expulsion options before improvement activation. The annex
failure handler returns action one for air units and requests a notification.
The new city's report and signal precede the previous city's worker
reallocation and report.

## Plot yield modifiers

The single-plot initializer
retains index zero if the owner lacks a plot interface.

`AdjustPlotYield::Initialize` takes the resolved Q8 amount and yield index
ranges. It converts amounts with a signed right shift and accepts one
amount for all yields or one per yield. Duplicate yield entries accumulate
on the first matching row and a zero result leaves that row in place.

A missing handle returns an empty list. A matching handle
requires a bound modifier system. Holding a copy can postpone effect cleanup
until the last reference is released.

Reinitialization
unsubscribes and releases that owner even if the new target is invalid.
This does not extend the lifetime of the placement, city or map.

The subject’s city interface
resolves the current purchasing city instead. In geometry-only scenarios, the subject still resolves its plot
by index and the data has no terrain-backed plot.

The new subject is visible to listeners before the old subject is removed.
The new handle becomes the plot's yield source after removal. Changing the
working city is separate. Preview queries for an improvement use a temporary
subject with the override and leave the plot's normal source intact.
Removal erases the ordered entry before notifying the modifier system. Its
temporary-subject path drops tracking without reversing the discarded data.

## Evidence

* The archived capital is under
  `c6-re/artifacts/linux-small-found-city/frozen-37ac623/source/artifacts/native-small-found-city-1`.
  The phase 1 and 4 actor fields, component lists and formation record
  show owner 0's Settler 65536 at (18, 11) becoming delayed-dead at
  (-9999, -9999). Activity changes to 0x490cc8e1 and timer to 1. The
  formation stays at (18, 11) and moves remain 512 raw. The game sync
  stream stays at seed 3017048674, 601 calls, zero resets and locks,
  synchronous byte 1. The v51 city header at byte 747 in
  `action/after-player-0-0.bin` gives ID 65536, location, population
  one, both capital flags and transfer hash 0x61723064.
* In `c6-re/artifacts/linux-second-city/native-1/action` the setup gives
  Settler 196610 and destination (16, 7). The corresponding city header
  at byte 19364 gives ID 131073, population one and both capital flags
  clear. The later component list retains only Warrior 131073 and its
  formation for owner 0.
* Checks of
  0x27bb6e0 and 0x27bb7d0 establish the sparse free-list order. Disassembly
  at 0x23f1840, 0x23f1970 and the three collection initializers establishes
  modifier dispatch.
* City destruction and placement removal have
  the limits documented for city transfer.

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
walks the registered variables.
The ordinary versioned city save has a different order. Cultural identity
has an independent archive. PostAutoArchiveCreate sets the component ID from
the loaded owner and object ID. The outer key selects a low-16-bit slot.
DestroyCity at `0x28bc500` calls EditCity and Cities::Find. At `0x2a5cc9c`
the lookup excludes UINT32_MAX and then selects the low slot. Destruction
uses the current occupant in transfer mode.

See the [archive records](functions/city_archive.tsv).

### District archive notifications

`Context::Instance::RegisterAutoArchiveTypes` registers the two
[District::Instance callbacks](functions/district_archive.tsv) at
`0x290d19b` and `0x290d1a2`.
`CreateAt` at `0x2ae12a0` jumps to `AddAt`, which reuses a nonempty
low-16-bit slot at `0x2ae3fa7` regardless of generation. The constructor at
`0x291d4b0` registers 29 fields.
The executable reads the inner header at `0x3c451aa` and iterates the
registered variables at `0x3c45ad0`. Neither this loop nor the callback
shows a rollback. The behavior of the underlying stream on a short read
has not been compared live.

XP2 allocates before loading and performs no such checks in this callback.

XP2 calls the district destructor
at `0x2ae41e4` before clearing the occupied pointer. Placement
storage is reclaimed after the player removes the slot. The owning city's
serialized district ID list is independent. No razing or production events fire.
