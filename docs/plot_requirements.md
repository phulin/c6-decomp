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
