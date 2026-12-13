# Plot requirements

The [function records](functions/plot_requirements.tsv) cover the terrain,
feature and adjacency requirements. Register the type name and resolved
hash with `PlotConditions::Register`. The existing appeal base resolves the
subject's current plot and subscribes to movement. The host supplies
per-definition arguments, terrain class hashes, tag definitions and the
feature placed and removed signals. A feature event must follow the map
write. Keep the terrain and query bindings alive for the registered leaves.

The neighborhood includes the center before the minimum distance filter.
Both range arguments default to one, shift from signed Q8 and retain their
low byte. Fixed subjects return a permanent result when all eligible plots
agree on that permanent result. An empty range returns `NeverMet`. Mixed
permanent matches and misses return `Met`. Mobile subjects stop testing
at the first match and use ordinary states.

Coast checks use shallow water. Coastal land checks use the default ocean
size threshold. The river requirement checks the subject plot's own river
edges. An owned plot passes the capital continent requirement when the owner
has no capital. If a capital exists, its owner's recorded home continent
must match. An unmatched natural wonder gives a permanent miss, but a
matching wonder gives the ordinary met state.

Synthetic tests exercise the live map, tag repository, range narrowing,
all four adjacency outcomes, unit movement and feature changes. The jump
table at Linux XP2 RVA `0x2e5cfe8` supplies the fixed-plot state transitions.
No engine comparison was run.

## Resources and improvements

The resource class, tag and type tests see the raw tile. A type miss is
permanent for a fixed subject. The tag test subscribes to no harvest
events. A plot with any resource passes on unowned land. On owned land
the owner's visibility rules apply. The separate resource-visible test
reads the context player's recorded resource layer. It accepts any entry
other than the signed sentinel, even if that entry differs from the
current resource. Improved resource classes require an owner, an unlocked
resource, a matching class name and an intact improvement with a matching
resource hash.

Bind the player and optional plot-yield interfaces on PlotConditions.
The improvement type test checks the preview override before the live
tile. It then checks whether the subject player could ever have the
improvement. A pillaged improvement still satisfies the any-improvement
test. It fails the live type and adjacency tests.

Send events after updating the map. The constructed, destroyed, pillaged
and repaired signals carry the plot and type. Destruction also carries the
player. At Linux XP2 RVA `0x2405b40`, the adjacent improvement callback
passes the player argument to the type filter. The test uses distinct
player and improvement IDs to preserve this behavior. Only the type
field of the temporary improvement reference reaches the filter. The
resource callbacks use the subject plot index or the context player as
appropriate. Annexation, harvest and owner visibility have separate
subscriptions. The host supplies the event stream and resolved arguments.

Direct tests use synthetic plots, live player technology and visibility
layers, a plot-yield preview, and separate movement and map signals.
No engine comparison was run for these requirements.

## Districts, buildings and wonders

Bind a placed district to the plot and supply the district replacement
rules. Both a live deletion mark and a separate capture record can make
the district inactive. The any-district and functioning checks exclude
internal districts. The type and tag tests can match them. The tag
test reads a byte at offset `0xb8` that neither the constructor at
`0x25d5ea0` nor the initializer writes. Supply the observed flag through
`district_tag_functioning`. It defaults to false. Tests exercise both
branches.

The district change handlers compare raw coordinates, except that the
any-district check compares plot indices. A wrapped coordinate can give
different answers. District adjacency accepts a direct replacement, but
its construction and destruction callbacks filter by the exact type.
Pillage does not trigger this adjacency check.

Adjacent buildings must be intact and located on the neighbor. Wonder
adjacency checks matching plot owners, district pillage and completed
construction. Its events use the subject city owner and the wonder
definition table. Emit these signals while referenced objects are alive.
Tests use synthetic districts, a live combat view, city buildings and
shared plot state.

## Unit and owner plot requirements

The [unit plot records](functions/plot_unit_requirements.tsv) use the same
factory. Bind the context and subject interfaces separately. Supply signed
Q8 distance arguments through the range fields, with a default of one.
The owner pair retains the full integer distances. When both locations
are fixed, distance by itself gives a permanent result. In-range war
checks remain mutable and use the live diplomatic pair. Unit movements,
war and peace refresh different participants.

The unit-city any-district requirement tests the context location but
filters changes using the subject unit and its location. The same-owner
variant checks the entire owning city. It passes the functioning argument
as the completion flag to the city lookup. A completed, pillaged entry
can therefore pass that test. Friendly territory uses the context unit
and the movement territory rules, including suzerains and alliances.

The embarked requirement at `0x23c8ef0` checks a signed byte count and
then passes layer `-1` to the unit container. At `0x2a4e6c0` that ID
returns the empty vector. The tests preserve the observed call even
when layer zero has an embarked unit. This path needs a live comparison
to establish whether a nonempty fallback is possible. The tests use
synthetic rosters, city state, diplomacy and movement events.

## Units in a neighborhood

The friendly tag test at `0x238a8f0` scans the context plot, including
its center by default. It stores a bit per unit definition at initialization.
The friendly type test at `0x238b0b0` scans the subject plot, excludes the
center by default, and accepts both the requested type and its replacement
for the candidate's owner. Both scan every unit layer. Movement callbacks
prefer the subject's interfaces and fall back to the context. A matching
arrival can set the state immediately. The type callback accepts arrival
at the center even when the scan excludes it.

The other two type checks use the context unit's actual location and
require the owner's resolved build type. The adjacent check uses layer
zero. The same-plot check passes the numeric LayerIndex as a layer ID.
The nearby tag check caches a successful tag lookup on the subject,
then compares the two locations without testing their diplomatic relation.

The flanking check counts foreign combat units on layer zero around
each context occupant. Two units on the same neighbor can qualify.
Its movement callback checks for an occupied water plot on the subject.
Tests use synthetic rosters, movement components, tag tables, diplomacy
queries and signal delivery. No live comparison was run for these cases.
