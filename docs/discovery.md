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

[Tests](../tests/discovery.cpp) exercise zero-delta revelation like the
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
respective callback. Notifications, clan sightings and other subscribers
still use hooks.
No native comparison ran. Scratch players, serialization, localization
and changes to occupancy during delivery are outside this test.
