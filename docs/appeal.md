# Plot appeal

[Building completion](production.md) remains partial.

## Game state

The yield definitions carry signed whole appeal contributions. The
plot's district pointer, owner, city slot and building location must reflect
current placement. Appeal resolves the city through the harvest world's
founding records, including its growth and buildings.

* Owned plots read their signed 16-bit cache.
* Assignment refreshes the neighbors before the workability test.
* `changed` dispatches to gameplay listeners. `track_plot_edit` represents the
  edit of the map's plot vector on a successful mutable lookup, including
  when the cache stays unchanged.

## Calculation and updates

The center starts with the owning city's extra appeal. A natural wonder
adds five and returns. Water returns zero, discarding the city contribution.
A mountain adds four and returns. Otherwise a river or lake adds one.
A pillaged complete district with a resolved city and a pillaged improvement
each subtract one. The map then visits ring one.

Each neighbor uses its own city. A completed district adds its definition
value and loses one for pillage. A wonder uses the city's building presence
instead of either district flag. A defined feature adds its value and the
city's first matching feature modifier. Terrain, the improvement pillage
penalty and the improvement's definition value apply independently. A
positive bonus from an established governor requires a feature ID and no
improvement. Finally a center feature with an add civic grants one if the
owner has that civic or a modified unlock. A planted feature skips this step.

The city and governor effects consume resolved Q8 arguments with an
arithmetic shift by eight. The feature effect also needs the resolved
definition index. A missing modifier is appended even for zero. Cancelling
an existing modifier replaces it with the last row and reduces the size by
one. The effects do not force a cache refresh. The governor effect is
available through the existing promotion row dispatcher.

All arithmetic wraps in 32 bits. UpdateOnly compares the full calculation
with the sign-extended cache. Only a difference writes the low 16 bits,
dispatches the full result and reports event `0x359703a2`, in that order.
An out-of-range result can therefore signal repeatedly. Update visits the
center first and then adjacent directions zero through five. The worker
variant omits the center. It refreshes each neighbor before calling the
predicate and refreshes the same neighbor again on true. Listeners can
change relevant state between visits.

`PlotIsAppealBetween` uses the shared requirement framework. Resolve the
subject's plot and, when needed, a separate plot index. Return a movement
signal for a unit subject, selected by its component ID. Movement invalidates
the requirement. Appeal changes invalidate it only for the matching index.
Testing queries appeal afresh with inclusive defaults of −1000 and 1000.

## Evidence

Additional disassembly checks covered the coordinate entry
at `0x2bd3900`, the building caller at `0x2859971`, effect and requirement
arguments, cache operations and signal order.
