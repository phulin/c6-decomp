# Settler founding on Linux XP2

[Function records](functions/found_city.tsv) cover 53 distinct addresses.
42 have their gameplay control flow implemented and eleven are partial. The
[tests](../tests/found_city.cpp) call each directly.

## Using the operation

Bind a `found_city::World` to [starting grants](starting_grants.md) and a
[religion manager](religion.md) for the same map. Register a
`found_city::FoundCity` instance in `skip_turn::Context::handlers` under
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
  city lists and optional identity context as they change. Supply religions
  with automatic spread by index.
* The required `workers` query returns [worker inputs](growth.md) in
  stable city index order starting with the center. Refresh current plot
  ownership and yields on each call. The `buyable` query supplies ordered
  candidate plot indices for acquisitions beyond the first ring. The
  host supplies naming and can apply further effects synchronously in
  `dispatch`. Keep the active objects valid during each call.
* Use `Record::turn` with [city activation](city_turn.md), its own
  buildings for production and the starting-era fields in `Record::growth`
  alongside live building, food, housing and amenity sources. Production
  and worker queries still need the appropriate definition tables.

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

Of the six founding hooks in placement, growth, buildings, queue and turn
manager immediately return. Culture visits every eligible first-ring plot,
including when its budget has reached zero. Each unfilled tile then gives
one attempt through `CityCulture::GetNextBuyablePlot`. A nonempty candidate
list consumes a gameplay draw even with one candidate. Annexation changes
ownership, reallocates workers, signals, then adjusts the previous city's
count and workers. The citizen hook adds the center worker. Starting
buildings precede the final assignment. Creation signals precede home
continent tracking, capital status, palace grants, loyalty and the
production check. Automatic religion spread applies twice the pressure
needed for a majority after creation.

Even if creation returns null, Start calls delayed destruction and sets
the action flag. An ordinary Settler leaves the map immediately and
retains its roster and formation entries. Later disposal through
[unit lifetime](unit_lifetime.md) invalidates those references. Supply
the processing boundary after releasing the operation manager and any
formation references.

`World::Remove` drops occupancy before withdrawing the cached sight
footprint. It then invalidates the unit location and emits the unit
removal report. A city on the old tile gets the city report, otherwise
a district gets the district report. Repeated removal has no effect.

## Plot ownership

Founding and [gold purchases](purchase.md) share the city's owning and
working IDs, terrain, base domain mask and yield effect. CityHexspace
generates the axial offsets in increasing ring order, starting at the
positive row corner. It preserves indices for positions outside the map.
Use the landmass sizes for coastal checks. Sea is valid on water and in
cities with passable water of at least one tile next to them. The mask
also permits air and hover, and permits land on dry plots. This is the
base pass before district-specific effects.

A player change removes sight from the plot and six neighbors in direction
order before the ownership report and signal. The new owner gains sight
afterward. A same-player city change leaves sight alone. Bind the manager
through `grants.game.visibility` for both territory and improvement sight.
The `visibility` callback remains available without a manager. The grant
roster provides player validity. The ordered yield collection appends a new
effect and signals addition before removing the old effect. Object
construction, modifier evaluation and destruction listeners are external.
Ownership sets the working city separately after this replacement.
The ELF at `0x2a41e70`, `0x2bc8db0` and `0x2a41a80` and the supplied
`c6-re/docs/linux-city-district-state.md` establish these paths.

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
* City allocation assumes contiguous starting slots. Unit and formation
  slots can be reused after destruction. The district, terrain, improvement
  and building paths omit detailed builder effects. External effects
  include naming, AI, visibility, expulsion, cost refreshes, starting
  building grants and signal subscribers. City initialization and
  failure cleanup omit general resets, transfer and teardown logic.
  The minimum-distance enumeration used only for reporting is tested
  separately. Other reporting and notification paths are incomplete.
  The original scheduler's death processing and RNG draws in omitted
  subscribers remain open.
