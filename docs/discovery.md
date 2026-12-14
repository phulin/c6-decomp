# Viewing a discovered plot

Bind `Initializer::visibility` to the [sight manager](visibility.md) and
`Manager::discovery` to a Discovery with the same [unit roster](starting_grants.md),
map, [plot rules](plot_yield.md) and continent definition count. Do this
before player initialization so that the unit, feature and continent flags
are sized in definition order. The map must be available before sight
initialization. Keep the plotted unit list stable during callback delivery.

The Linux XP2 path at `0x2bc3790` visits diplomacy even on an unknown plot.
Current sight visits foreign units in layer insertion order and then checks
the continent. Each new unit type signals once per player. The Barbarian
clan callback can still run for subsequent sightings with a valid origin.
A continent produces a player signal, a unit signal if the source resolves,
and notification `0x342afde6`.

First discovery in either revealed or visible state can report a village
(`0xe5cc5a74`) or a natural wonder (`0xb1c06f51`). A wonder signals once
per feature type. The relic loop retains the capital and reads the award
count again after each creation request. Only a first discovery with
current sight can award circumnavigation. It requires at least one revealed
plot per column, independent of map wrapping.

[Tests](../tests/GameCore/Player/Discovery.cpp) exercise zero-delta revelation like the
capital discovery described in `c6-re/docs/linux-first-contact-cities.md`,
then positive sight on the same plot, missing units, a changing relic
count, and discovery across a non-wrapping map. These are synthetic checks
against the [pinned code paths](functions/discovery.tsv).

Bind `Discovery::contacts` to the [contact manager](contact.md) for diplomatic
meetings. The test follows a unit and a territory revelation separately
through to a single opening statement. A unit encounter listener sees both
contact flags already set. Supply each player's [relic manager](relics.md)
in `relic_players` to place awards. With two awards and one vacant slot the
test records one work and one gameplay draw. Each binding replaces its
respective callback. Notifications and other subscribers
still use hooks.

## Encountering a moving unit

Placement dispatches diplomacy at `0x2c423ad` followed by the unit rules at
`0x2c423d6`. Starting grants use the discovery binding on game visibility.
The shared placement routine also uses this binding for operations with
a live grants roster. `Simulation::SkipTurn::PlacementEffects::discovery` can override
it. The starting roster test moves a unit from unseen ground into existing
human sight and checks the opening statement inside the encounter listener.
The Jump test checks an encounter after the two placement rule listeners.

A moving unit registers its type with each other living player with sight
at its destination. Independently, an active Barbarian Clans game checks
the destination and its six neighbors for camp improvements. Bind
`Discovery::barbarians` with the same plot rules and the current tribe slots.
The capability set tests hash `0x6e293fcc`. In its absence `clans_active`
supplies the switch. The first tribe matching a camp location gains a
point against the foreign owner. No sight or tribe alive test applies here.

When a barbarian gains sight of a foreign unit, each affiliated barbarian
at the origin plot adds a point for its own tribe. Supply each unit's
`barbarian_tribe` index. This path needs live occupants in every layer.
Points are sorted stably in descending order after every addition. Selection
uses the first known player other than the instigator, with no RNG draw.

The Linux symbol list under `c6-re/artifacts/linux-unit-activation-managers`
and the pinned XP2 instructions establish the callbacks, sort and lookups.
No native comparison ran. Scratch players, serialization, localization
and changes to occupancy during delivery are outside this test.
