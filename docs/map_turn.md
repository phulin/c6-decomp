# Map component turns

The [function records](functions/map_turn.tsv) cover the Linux XP2 feature and river turn paths. The [tests](../tests/GameCore/Map/Feature/Manager.cpp) use a synthetic 5×4 map with horizontal wrapping. The evidence is static analysis and unit tests. There is no live comparison for these methods.

## Map registration

The XP2 map registers Feature after Route. Supply a `Simulation::Components::FeatureComponent` factory borrowing the feature manager. `GameCore::Map::Feature::Manager::Get(game)` and `Edit(game)` resolve the saved slot on the current game map. Missing and mistyped local bindings return null. The [registered world turn](../tests/Serialization/GameStream.cpp) uses this slot for feature work and passes the same manager to random events.

The native constructors at `0x2dd9250` and `0x2dd9760` construct the owned containers and the normal volcano's custom name. Placement fills the scalar fields. The simulator uses −1 for unassigned plot, type and activation turn, and zero for the discovering civilization hash. Copying a site duplicates its vectors and name. Moves use standard C++ storage transfer.

## State and order

`GameCore::Map::Feature::Manager::DoTurn` reads the same `Simulation::World::Volcanoes` that the [world turn](turn.md) uses for activation. It checks normal volcanoes in storage order, then natural wonders, then rebuilds the eruption susceptibility list. A normal volcano reports its own plot before its affected plots. A natural wonder reports only the first tile of a nonempty footprint. Expiry reporting is independent of whether a volcano remains active.

Normal volcanoes with a positive activation turn contribute their entire stored affected list. Wonders use the first nonempty footprint matching the feature. The adjacent-plot call at `0x2dd6d28` passes the outer footprint index as its direction. The inner counter controls six repetitions. Each valid, passable neighbor with a feature other than -1 therefore contributes six copies. The visibility query filters this cache in order, testing revelation before current passability. Initialized wonder footprints must fit the six directions supported by [geometry](geometry.md).

`GameCore::Map::River::Manager` uses river pointers in model order. The caller supplies initialized, valid plot indices and connects the same instances to `Plot::floodplain_river` for [plot yields](plot_yield.md). A lookup by river type returns the first match. A location lookup skips matches without floodplains. Marking a flood updates every match, including rivers without floodplains. The prevention flag is stored with the flood and sent only in its start report.

Both turn paths compare the current game turn with the latest record's start plus duration, wrapping at 32 bits. Only equality sends expiry reports. Repeating the turn repeats them, and skipping the turn misses them. Status queries compare the signed end turn with the current turn and leave output parameters untouched after expiry. Histories persist for severity counts and yields. Map generation suppresses start reports while still appending records. These paths consume no random numbers.

## Volcano setup and eruption risk

Bind `Simulation::MapTurn::VolcanoManager` to the terrain builder, world random events,
event manager and rivers for one map. Initialize before loading any sites.
Reset clears feature yields, per-plot lists, both site lists, the plot lookup
and climate ice. The turn manager's susceptibility cache survives until its
next calculation. Keep the map and event objects alive for the terrain
builder's placement callback. Rebuild the lookup after loading sites. Later
normal sites overwrite earlier sites at a plot and wonder footprints overlay
the normal entries.

Normal placement at `0x2dd1e90` appends the center and the radius-one
neighbors in [geometry](geometry.md) traversal order. It reads configured
realism and expected game turns. Positive frequencies set the Q8 period to
turns divided by frequency and the Q8 chance to 100 divided by that period.
Unfilled severities start with a period of −1 and a chance of zero.
`GetVolcanicPeriod` finds one type per matching normal site, including
unnamed and inactive sites. For each type it uses the first matching site's
periods and recomputes chances at or above the minimum severity, including
negative periods. Supply nonnegative severity indices and nonzero divisors.

The virtual calls in `0x2dd6680`, `0x2dd67e0` and `0x2dd69a0` resolve
through the XP2 feature manager table at `0x3b04a60`. A passable tile off a
floodplain can suffer an eruption beside any volcano. Susceptibility requires
an active neighbor and allows floodplains. For current effects, a volcano
checks only its own eruption history. Other passable tiles off floodplains
take the first erupting neighbor in direction order. These queries consume
no randomness.

The [map turn tests](../tests/GameCore/Map/Feature/Manager.cpp) check period arithmetic and
repeated type lookups. The [plot view tests](../tests/GameCore/Map/Plot/Instance.cpp) check
registration through terrain placement, flood exclusions, lookup rebuilds
and notifications. The evidence for these paths is static disassembly of
Linux build 15296837 and synthetic inputs.

## River structures

For [Breach Dam](spy_operations.md#breach-dam), supply the initialized instance ID for each river and the per-plot ordered ID lists in `GameCore::Map::River::Manager::plot_river_ids`. Each ID resolves to the first matching instance. Missing IDs are skipped and repeated types remain in order. These lists are separate from floodplain membership. The [river manager](rivers.md) can populate them through edge edits, or a host may load them from a map.

`DamageAllStructures` at `0x2de95e0` looks up the first river with the selected type. On each floodplain plot it calls [district pillage](disaster_damage.md) if present, then checks the live improvement and pillages it if present. Use the same map and cities for both managers. The [mission tests](../tests/GameCore/Unit/Espionage.cpp) cover duplicate tiles, overlapping river footprints and an improvement added by a district callback.

## Evidence and boundaries

The local inventory identifies the virtual turns at `0x2dd3610` and `0x2de67b0`. The supplied Linux research file `evidence/linux/river-flood-dependency-source-1.json` covers flood marking and duration. Matching build 15296837 disassembly supplies the manager loops, event history queries, report arguments and susceptibility calculation. The call at `0x2de811e` passes the result of flood prevention district and wonder checks into flood marking.

The caller provides the current turn, initialized affected lists and footprints, map generation state and any visibility and reporting subscribers. When reports are enabled, supply both the observer's revealed-state lookup and the event sink. Visibility is queried separately for each report. Map generation, event selection, damage and fertility changes are outside these turn methods.
