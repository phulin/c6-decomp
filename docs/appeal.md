# Plot appeal

The [appeal rules](../src/GameCore/Rules/Appeal/Instance.cpp), [city effects](../src/GameEffects/Effects/Appeal.cpp) and [governor effect](../src/GameEffects/Effects/Governors.cpp) cover the calculation, the plot cache,
map and worker updates, city and governor changes and the corresponding plot
requirement. The [function records](functions/appeal.tsv) identify 44 distinct
Linux XP2 addresses with [direct tests](../tests/GameCore/Rules/Appeal/Instance.cpp).
[Building completion](production.md) remains partial.

## Bindings

Construct `GameCore::Rules::Appeal::Instance` with the [planting manager](builder_operations.md).
Use the same terrain, harvest, builder, city and player stores as the rest of
the map. The yield definitions carry signed whole appeal contributions. The
plot's district pointer, owner, city slot and building location must reflect
current placement. Appeal resolves the city through the harvest world's
founding records, including its growth and buildings. Supply governor managers
by owner. An omitted manager represents no assigned governors.

* `BindMap()` installs the calculation for unowned plot yield queries and the
  update callback used for terrain changes, feature additions and removal.
  Owned plots read their signed 16-bit cache. Populate caches on load or
  invoke `UpdateOnly` for each initial plot.
* `BindWorkers(inputs)` uses the supplied worker locations in city order.
  Assignment refreshes the neighbors before the workability test.
* Use `CityUpdater()` for the plot-index callbacks in `PillageEffects` and
  `GameCore::City::Districts`. Building completion, damage and repair first look
  for the pillage binding and then the district binding. For a plot object,
  call `Update(plot.GetLocation())`. Keep the instance and borrowed objects
  alive and at stable addresses while these bindings are in use.
* `changed` dispatches to gameplay listeners. The optional `report` hook
  receives the event hash and location. `track_plot_edit` represents the
  edit of the map's plot vector on a successful mutable lookup, including
  when the cache stays unchanged. Save tracking itself remains external.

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

## Evidence and limits

The source checks used Linux XP2 with SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The supplied c6-re notes in `docs/native-arena-appeal-static-contribution.md`,
`docs/native-arena-appeal-reuse.md` and `docs/native-arena-city-player-profile.md`
cover the root query, ring contributions, repeat visits, edit tracking and
citizen caller. Additional disassembly checks covered the coordinate entry
at `0x2bd3900`, the building caller at `0x2859971`, effect and requirement
arguments, cache operations and signal order.

The tests use synthetic maps and initialized definitions. They check both
RNG call counts across terrain, feature, yield and worker operations.
No original engine ran for these tests. Use dense definition collections
with valid references. Out-of-range rows are absent. Interior null definition
slots have no representation. River presence uses the terrain layer's
positive-count flag. The existing lake query derives landmass water status
from the plot. Supply consistent landmass and terrain state. The argument
processor, external reports, movement event delivery and arbitrary signal
subscribers are outside this implementation.
