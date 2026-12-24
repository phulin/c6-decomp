# Plot requirements

The [function records](functions/plot_requirements.tsv) cover the terrain,
feature and adjacency requirements. The existing appeal base resolves the
subject's current plot and subscribes to movement. A feature event must follow the map
write.

The neighborhood includes the center before the minimum distance filter.
Both range arguments default to one, shift from signed Q8 and retain their
low byte. Fixed subjects return a permanent result when all eligible plots
agree on that permanent result. An empty range returns `NeverMet`. Mixed
permanent matches and misses return `Met`. Mobile subjects stop testing
at the first match and use ordinary states.

The river requirement checks the subject plot's own river
edges. An owned plot passes the capital continent requirement when the owner
has no capital. If a capital exists, its owner's recorded home continent
must match. An unmatched natural wonder gives a permanent miss, but a
matching wonder gives the ordinary met state.

The jump
table at Linux XP2 RVA `0x2e5cfe8` supplies the fixed-plot state transitions.

## Resources and improvements

The resource class, tag and type tests see the raw tile. A type miss is
permanent for a fixed subject. The tag test subscribes to no harvest
events. A plot with any resource passes on unowned land. On owned land
the owner's visibility rules apply. Improved resource classes require an owner, an unlocked
resource, a matching class name and an intact improvement with a matching
resource hash.

Send events after updating the map. The constructed, destroyed, pillaged
and repaired signals carry the plot and type. Destruction also carries the
player. At Linux XP2 RVA `0x2405b40`, the adjacent improvement callback
passes the player argument to the type filter. Only the type
field of the temporary improvement reference reaches the filter. The
resource callbacks use the subject plot index or the context player as
appropriate. Annexation, harvest and owner visibility have separate
subscriptions.

## Districts, buildings and wonders

The tag
test reads a byte at offset `0xb8` that neither the constructor at
`0x25d5ea0` nor the initializer writes.

A wrapped coordinate can give
different answers. District adjacency accepts a direct replacement, but
its construction and destruction callbacks filter by the exact type.
Pillage does not trigger this adjacency check.

Adjacent buildings must be intact and located on the neighbor. Emit these signals while referenced objects are alive.

## Unit and owner plot requirements

The [unit plot records](functions/plot_unit_requirements.tsv) use the same
factory.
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
returns the empty vector.

## Units in a neighborhood

The friendly tag test at `0x238a8f0` scans the context plot, including
its center by default. It stores a bit per unit definition at initialization.
The friendly type test at `0x238b0b0` scans the subject plot, excludes the
center by default, and accepts both the requested type and its replacement
for the candidate's owner. Both scan every unit layer. Movement callbacks
prefer the subject's interfaces and fall back to the context. A matching
arrival can set the state immediately. The type callback accepts arrival
at the center even when the scan excludes it.

The nearby tag check caches a successful tag lookup on the subject,
then compares the two locations without testing their diplomatic relation.

The flanking check counts foreign combat units on layer zero around
each context occupant. Two units on the same neighbor can qualify.
Its movement callback checks for an occupied water plot on the subject.
