# District placement

The Linux XP2 inventory links the queue's front check at `0x2857170` to
`Map::Improvement::Builder::CanHaveDistrict` at `0x2a3b780` through the
call at `0x2857547`. The control flow here comes from disassembly of the
pinned Linux XP2 library (SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`). The [queue records](functions/cities.tsv)
cover the admission, front and creation calls.

## Game state

Each allocated player
and its cities share one roster.

The builder overload compares the plot's owning city ID against the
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

`GetNext` counts only matches for its zero-based ordinal and skips
unresolved references. Flood and fallout queries use the selected instance.
A contamination message gets the turn count from the first district of the
type, which can be a different instance.

The indirect call at `0x28579e0` resolves through the Linux
`Rules::Cities::Instance` vtable relocation at `0x3ae2980` to
`IsAdjacentToCanalWonder` at `0x2bd6610`. It selects the last canal wonder
in building order and tests the first owned neighbor with that wonder.
An unfinished match rejects even a preview. Flooding and contamination
block execution only.

The no-location scan writes nonempty vectors under `0x2c755c3a` for owned
rejected mountains, `0xb66e0de5` for potential sites on rejected owned
plots and `0x7341ab55` for accepted plots. They stay in city hexspace
order. Only the accepted vector determines success. An accepted explicit
site can append feature, resource, improvement and extra production warnings
in that order under `0x65b91e04`. The last warning gives extra turns followed
by extra production.

The queued check at `0x2857170` accepts independent technology, civic
and placement bypasses. A queued repair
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

The setter clears pillage before removing the improvement. Creation yield rows can require
the old improvement and scale by the updated appeal. The plot vtable
relocation at `0x3ae23d0` identifies `GetAppeal` at `0x2bc96c0`.
Only positive scales and signed 32-bit products reach the player's Q8
`grant_yield` callback. Setting the same type returns before these effects.

After locking cost and signaling
the start, new placement sends `0xc3183902` and a resumed site sends
`0x6d7163b0`. Visibility reporting precedes citizen reallocation.

## District lifetime and completion

The pinned XP2 disassembly
at `0x291e020` initializes the instance. Construction gives the district
stable damage storage, a combat view and its own yield lists. The player
manager allocates the ID before setting location, parent city and type.

The [player district functions](functions/district_instance.tsv) allocate
eight slots per block. A new block appends free slots in ascending order.
Removing a district puts its low 16 bits at the front of the free list.
Ordinary creation advances the high half of the ID with unsigned wrap. Placement owns the stable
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
`unregister_district` observer runs before storage is reclaimed. No native replay was run.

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

At `0x2884eae`, direct creation calls the instance setter after adding
the district to the city and plot. City placement at `0x28bd4db` and queue
completion at `0x2859bc5` call the city manager with both flags true.
The manager checks the best route after instance completion, including
when the flag is cleared. The queue clears
production progress after the route update.

The instance writes the flag first. A true flag with a live city signals
the player, then the game with the second flag. Repeated calls repeat
these effects. An exact district grant map takes precedence over the
replaced district's map even when all counts are zero. Every nonzero
entry gets one attempt, then loses one count even on a missing unit
definition. Regular grants resolve the player's
unit replacement and use the first conflicting resident to search within
one hex. The fallback uses ascending unit hashes and may differ
from XP2. The instance setter itself makes no direct random draw.

## Player construction grants

The game signal runs the player's extraction update first.
The district listener at `0x2ae2b90` skips a missing site or definition,
a foreign or internal district, and a clear construction flag.

The first matching class grant selects a unit through the player's stats
and live training eligibility. An unavailable class ends the search. City
training uses the exact district type's location, formation zero and unit
replacement. The grant then adds the optional ability to the created unit.
A building completion at `0x2ae2b00` can repeat the grant for the player's
replacement of its prerequisite district.

Only after the unit attempt does XP2 count complete districts of this type
or its replacement, including pillaged ones. Counts above one stop the
remaining grants. A specialty district can give one free building. Each strictly
lower definition cost sets a new threshold before eligibility is checked.
An ineligible minimum leaves the previous selection in place. The queue
creates the selected building on the district plot at 100 percent with
replacement and without salvage. Its listeners finish before the specific
district envoy award. A non-specialty district outside the city center can
award general envoys first. Each positive award changes player influence
separately, allowing a subscriber to affect the next award.

The [function records](functions/player_districts.tsv) use the pinned Linux
XP2 disassembly.

City yields use the live district's base and adjacency changes, appeal
rows and regional modifiers. A building copying district yields resolves
the player's replacement. A potential building's regional amount uses
the exact prerequisite district.

## Availability and cost

The Linux research note `c6-re/docs/native-arena-minimal-cache-producers.md`
lists a false argument. The pinned XP2 caller sets the argument to 1 at
`0x2842cac` before the call at `0x2842cb4`.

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

The ownership listener
at `0x2bd5360` runs after the new plot owner is visible to yields. If the new
city resolves, the listener reports any old protection before checking the
new city's building. A complete barrier drains and protects the plot before
reporting its location. An unfinished barrier or submerged plot loses
protection.

The unit effect changes the corresponding unit's slot counter. Both effects
take the whole part of signed Q8 Amount. Recommissioning checks the city's
location, then visits joined XP2 building rows in order and requests an age
reset for the first reactor with a nonnegative building location. The request
succeeds even if the [age manager](fallout.md) has no matching record.

The archive
`c6-re/evidence/linux/turn-active-player-caches-33670.json` identifies the
availability, knowledge and eligibility methods.

## City center creation

`City::Placement::Set` (`0x28bd1c0`) assigns plot ownership before
`SetDistrictType` (`0x2a3b5b0`) calls [district creation](functions/district_placement.tsv)
at `0x2884e10`. The [player roster](functions/district_instance.tsv)
allocates an ID at `0x2ae11c0`. The city and its center plot record this
ID before completion.
