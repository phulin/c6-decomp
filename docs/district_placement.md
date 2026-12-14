# District placement

The Linux XP2 inventory links the queue's front check at `0x2857170` to
`Map::Improvement::Builder::CanHaveDistrict` at `0x2a3b780` through the
call at `0x2857547`. The control flow here comes from disassembly of the
pinned Linux XP2 library (SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`).
The supplied `c6-re/docs/linux-city-district-state.md` and
`c6-re/evidence/linux/city-district-state.json` describe the city slot,
plot owner and district identity conventions. The [function records](functions/district_placement.tsv)
list the placement methods and their direct tests. The [queue records](functions/cities.tsv)
cover the admission, front and creation calls.

## Binding

Create one `Simulation::DistrictConstruction::World` over the [wonder](wonders.md) and
[improvement](builder.md) map bindings and the district definition span.
Keep one `GameCore::Player::Districts` per owner. For every city, keep a
`Simulation::DistrictConstruction::Construction` referencing the world and city, then call
`Bind` with that city's `GameCore::City::Districts`. These bindings and the shared
catalog must stay alive while the queue uses them. Binding initializes the
modifier vectors, connects population and hazard queries, and installs a
district cost count if the player has none. Supply definition indices in
the same order in the production and plot catalogs. Each allocated player
and its cities share one roster. The player and placement world must
outlive all bound queues. Test fixtures without district IDs can still
supply resolved city rows when there are no registered slots.

Use `World::CanHaveDistrict(plot, district, player, city_id)` for a potential
site. It resolves the city by the low 16 bits of the requested ID, obtains
the queue feature override and checks removal and harvesting in potential
mode. The builder overload compares the plot's owning city ID against the
full ID. An unclaimed plot can pass the potential check. Normal production
also requires the player's ownership. Both modes enforce the three-hex
radius when given a city. The public queue call with no plot scans the
city hexspace, skipping the center, and checks potential alternatives on
owned rejected plots. Only ordinary accepted sites make that search succeed.

## Branches with different effects

* A city center, national park or flooded site fails before repair. A
  completed district can only pass the map query as a matching pillaged
  instance belonging to this city. An unfinished match goes through the
  remaining tests, skipping the player limit, visible resource gate and
  one-per-city rejection. Public queue admission separately checks
  contamination. Queued repair uses the different results overload.
* For a fresh site, any nonnegative player limit activates a check for
  **any** existing instance of this type, including unfinished and pillaged
  ones. The queue compares its count to the numeric limit. City limits
  include replacements. Population counts exclude internal districts and
  include unfinished and pillaged districts requiring population.
* A player's positive required-feature counts supersede the district list
  for a land specialty. The district list takes precedence over the queue
  override, XP2 feature permission and removal. The native adjacency
  query named `CanBeBuiltAdjacentToCity` returns true when a prohibition
  applies. The builder then rejects a neighboring city of any owner.
* An aqueduct requires the owning center in the first ring. A lake,
  mountain, feature with hash `0x621f53a3` or crossing must be on another
  edge. Canals reject adjacent canals and count three or four transitions
  between connections and other neighbors in direction order, without
  comparing direction five back to zero. Optional XP2 row order controls
  which canal definition resolves first.
* A one-per-river site needs two incident edges of its floodplain river.
  An intact completed instance anywhere on that river blocks placement.
  A second query checks all instances owned by the city owner and allows
  the current matching site. A non-floodable river record itself returns
  true from the district query without setting the output owner.

## Queue checks and diagnostics

The public check resolves a district index or hash, checks both prerequisites,
replacement and player production bans, then searches for the first pillaged
match. `GetNext` counts only matches for its zero-based ordinal and skips
unresolved references. Flood and fallout queries use the selected instance.
A contamination message gets the turn count from the first district of the
type, which can be a different instance.

The indirect call at `0x28579e0` resolves through the Linux
`Rules::Cities::Instance` vtable relocation at `0x3ae2980` to
`IsAdjacentToCanalWonder` at `0x2bd6610`. It selects the last canal wonder
in building order and tests the first owned neighbor with that wonder.
An unfinished match rejects even a preview. Flooding and contamination
block execution only. A supplied `blocked_location` overrides the canal query.

The no-location scan writes nonempty vectors under `0x2c755c3a` for owned
rejected mountains, `0xb66e0de5` for potential sites on rejected owned
plots and `0x7341ab55` for accepted plots. They stay in city hexspace
order. Only the accepted vector determines success. An accepted explicit
site can append feature, resource, improvement and extra production warnings
in that order under `0x65b91e04`. The last warning gives extra turns followed
by extra production. Bind `production_yield_q8` to the city's district
production for both estimates. Its default is zero production.

The queued check at `0x2857170` accepts independent technology, civic
and placement bypasses. It records unmet requirements in `ZoningResults`.
A new site at the population cap tests `(count + 1) * population_per`.
The public check reports `(count - extra) * population_per + 1` instead.
For repairs, bind `at_war` to check each layer-zero occupant against the
district owner. The public check uses movement occupancy. A queued repair
can be marked contaminated and resumed at once. A missing plot can use
the external `has_build_location` result.

## State changes and limits

`PreCreateDistrict` writes the zoning plot and makes three independent map
queries before placement. They determine whether to clear a feature or
resource. The map setter can proceed even if the first answer is false,
which matters for internal grants. The map keeps stable district work and state
objects. The city production list, plot and city yield view share the
new state before the completion subscriber runs. The map setter ignores
a failed allocation, clears the improvement and awards creation yields.
The queue then fails its lookup and clears zoning. The front stays queued.
A failed legality check pops it and leaves the next order pending.

The setter clears pillage before removing the improvement. Bind
`World::pillage` to run repair subscribers. Creation yield rows can require
the old improvement and scale by the updated appeal. The plot vtable
relocation at `0x3ae23d0` identifies `GetAppeal` at `0x2bc96c0`.
Only positive scales and signed 32-bit products reach the player's Q8
`grant_yield` callback. A supplied `award_create_yield` replaces that
calculation. Setting the same type returns before these effects.

Bind `World::harvest` to the same builder and initialized visibility manager
to remove features, update deposit counts and refresh resource visibility.
Unbound maps clear the local fields only. After locking cost and signaling
the start, new placement sends `0xc3183902` and a resumed site sends
`0x6d7163b0`. Visibility reporting precedes citizen reallocation.

Supply initialized definitions, permissions, terrain, river crossings,
movement occupancy, war state, unlocks and any external site search.
The [district instance records](functions/district_instance.tsv) cover
identity, initialization, completion, building modifiers and regional
bonuses. Rebind borrowed views after ownership changes.

## District lifetime and completion

The supplied Linux city and district state audit establishes the low-slot
city lookup and the district component tag. The pinned XP2 disassembly
at `0x291e020` initializes the instance. Construction gives the district
stable damage storage, a combat view and its own yield lists. The player
manager allocates the ID before setting location, parent city and type.
It restores combat and assigns the archive ID from the live component
before the city and plot register the district. Supply `city_defenses`
for building and urban defense inputs.

The [player district functions](functions/district_instance.tsv) allocate
eight slots per block. A new block appends free slots in ascending order.
Removing a district puts its low 16 bits at the front of the free list.
Ordinary creation advances the high half of the ID with unsigned wrap.
A loader can supply a specific ID via `register_district`. This reserves
the slot without advancing the generation. Placement owns the stable
objects and enforces one district per plot. The player manager indexes
those objects in slot order. It accepts initialized storage for its
container operations. Clear retains capacity. The eight-byte store at
`0x2ae3c13` resets both the occupied count and the peak slot. See the
[district save records](district_stream.md) for slot order and restoration.

City initialization at `0x2884d90` assigns the parent and resets the
extra-district counter. `InitializeLists` at `0x2884c20` only queries the
definition count. Creation appends the full ID to the city list, stores it
in the plot attributes and then calls the completion setter. This list
keeps insertion order independently of the player's slot order. Index
queries check the bounds of this list. ID queries instead search the whole
player roster by low 16 bits, rejecting the all-ones ID. This includes
stale generation aliases and IDs belonging to another city. The type edit
at `0x2885230` skips missing slots and selects the first exact match.

Plot removal calls the city's district destruction method. Reports and signals see the
marked district while it is still registered. The city unlinks the plot
and its local views, then releases the player slot. The optional
`unregister_district` observer runs before storage is reclaimed. Supply
signal subscribers and refresh external references on transfer. Synthetic
tests cover ordinary placement, requested IDs, stale generations, reuse,
removal through wonders and the plot setter. No native replay was run.

District removal by instance at `0x2885100` first removes completed buildings
from a completed district's plot. The queue then cancels construction at
that plot, cancels orders for buildings requiring the district and clears
or reassigns repair progress. Destruction runs last. An incomplete district
goes directly to the queue. Its progress clears before destruction and
the queue then removes the remaining orders of that type.

On completion of a one-per-river district, `0x28b9f30` walks living
players, then city slots and city district IDs. It excludes the completing
city by owner and full ID. For the first matching unfinished site on the
same named river in each other city, it invokes district removal by type
and then queue removal by type. Both can check for empty production.
Bind the river manager and all participating cities for this path.
An explicit queue cleanup handler still takes precedence.

At `0x2884eae`, direct creation calls the instance setter after adding
the district to the city and plot. City placement at `0x28bd4db` and queue
completion at `0x2859bc5` call the city manager with both flags true.
The manager checks the best route after instance completion, including
when the flag is cleared. Bind `routes` for this step. The queue clears
production progress after the route update.

The instance writes the flag first. A true flag with a live city signals
the player, then the game with the second flag. Repeated calls repeat
these effects. An exact district grant map takes precedence over the
replaced district's map even when all counts are zero. Every nonzero
entry gets one attempt, then loses one count even on a missing unit
definition. Bind `person_unit_hashes` in class order and `people` or
`award_person` for Great Person awards. Regular grants resolve the player's
unit replacement and use the first conflicting resident to search within
one hex. Bind the city's training manager or `create_unit` for placement.
For multiple entries, supply the native per-map iteration sequence through
`grant_order`. The fallback uses ascending unit hashes and may differ
from XP2. The instance setter itself makes no direct random draw.

## Player construction grants

`Construction::Bind` connects the player district roster to the placement
world. Keep this world alive while [player events](player_events.md) are
connected. The game signal runs the player's extraction update first.
The district listener at `0x2ae2b90` skips a missing site or definition,
a foreign or internal district, and a clear construction flag.

The first matching class grant selects a unit through the player's stats
and live training eligibility. An unavailable class ends the search. City
training uses the exact district type's location, formation zero and unit
replacement. The grant then adds the optional ability to the created unit.
A building completion at `0x2ae2b00` can repeat the grant for the player's
replacement of its prerequisite district. Bind training to the same player
roster and ability definitions used by the city's regular units.

Only after the unit attempt does XP2 count complete districts of this type
or its replacement, including pillaged ones. Counts above one stop the
remaining grants. A specialty district can give one free building. Populate
`ZoningDefinition::building_references` in native reference order and bind
the city's building catalog and player eligibility table. Each strictly
lower definition cost sets a new threshold before eligibility is checked.
An ineligible minimum leaves the previous selection in place. The queue
creates the selected building on the district plot at 100 percent with
replacement and without salvage. Its listeners finish before the specific
district envoy award. A non-specialty district outside the city center can
award general envoys first. Each positive award changes player influence
separately, allowing a subscriber to affect the next award.

The [function records](functions/player_districts.tsv) use the pinned Linux
XP2 disassembly. The [tests](../tests/GameCore/Player/Districts.cpp) use synthetic
definitions, gameplay state and signals. They check a stable gameplay RNG
seed and call count for the grants. A separate synthetic wonder event
checks that two draws for technology and civic boosts follow the unit grant.
No native comparison was run for these grants.

City yields use the live district's base and adjacency changes, appeal
rows and regional modifiers. A building copying district yields resolves
the player's replacement. A potential building's regional amount uses
the exact prerequisite district. Bind the building production definitions
to resolve both queries. The separate growth inputs accept a borrowed
instance on each regional building copy and local district row. Discard
borrowed rows before destroying their source.

[District instance checks](../tests/GameCore/District/State.cpp) exercise
the state changes, signal order, live training and alternate placement,
route selection, building adjustments and regional effects with synthetic
inputs. Archive dirty tracking and priority are outside this model.

[Direct checks](../tests/GameCore/City/Districts.cpp) exercise these branches,
including rejected orders, both kinds of district counts across cities,
shared placement, cost locking, completion, overflow and unchanged
gameplay and map RNG counters. These are synthetic checks. The Campus
cost and progress values parallel the existing recorded example in
[production](production.md). No new native comparison was run.

## Availability and cost

Bind `Simulation::Score::Player::zoning` to the same `GameCore::Player::Districts` that
owns the player's district slots. The [district rules](functions/district_rules.tsv)
use its definitions, knowledge queries and replacement table.
`GetNumUniqueDistrictsAvailable` checks technology and civic eligibility
before testing whether the player can ever zone the type. Boost kind 33
uses this count when the culture component has a parent with districts.
The Linux research note `c6-re/docs/native-arena-minimal-cache-producers.md`
lists a false argument. The pinned XP2 caller sets the argument to 1 at
`0x2842cac` before the call at `0x2842cb4`. The simulator therefore counts
only specialty types for that boost. The test changes one definition's
population requirement while leaving the player's knowledge unchanged.

The average at `0x2b82530` divides completed instances of available
specialty types by the number of those types. It includes pillaged
instances and uses exact types. Single-precision division precedes Q8
conversion. A zero denominator returns zero. For [production](production.md)
the count of the requested type also includes replacements and unfinished
instances. When the player has an era, the lookup at `0x2b2bf10` resolves
the configured starting era's index, then reads the start row at that index.
A missing row yields a rate of 1. Explicit count, average and rate inputs
remain available for isolated queues.

## Ownership and effects

Bind `GameCore::City::Placement::lowlands` to the [climate manager](climate.md).
Its terrain and plot views must share the city's map. The ownership listener
at `0x2bd5360` runs after the new plot owner is visible to yields. If the new
city resolves, the listener reports any old protection before checking the
new city's building. A complete barrier drains and protects the plot before
reporting its location. An unfinished barrier or submerged plot loses
protection. The local binding runs before the optional host ownership
callback. Relative order with other native listeners remains unverified.

`CaptureDistrict::district` reads the slot modifier from the placed district.
The unit effect changes the corresponding unit's slot counter. Both effects
take the whole part of signed Q8 Amount. Recommissioning checks the city's
location, then visits joined XP2 building rows in order and requests an age
reset for the first reactor with a nonnegative building location. The request
succeeds even if the [age manager](fallout.md) has no matching record.

These checks use synthetic C++ state and pinned XP2 disassembly. The archive
`c6-re/evidence/linux/turn-active-player-caches-33670.json` identifies the
availability, knowledge and eligibility methods. No engine comparison was run.
