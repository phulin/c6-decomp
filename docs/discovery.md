# Viewing a discovered plot

The capability check uses hash `0x6e293fcc`.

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

## Encountering a moving unit

Placement dispatches diplomacy at `0x2c423ad` followed by the unit rules at
`0x2c423d6`.

A moving unit registers its type with each other living player with sight
at its destination. Independently, an active Barbarian Clans game checks
the destination and its six neighbors for camp improvements. No sight or tribe alive test applies here.

When a barbarian gains sight of a foreign unit, each affiliated barbarian
at the origin plot adds a point for its own tribe.
Points are sorted stably in descending order after every addition. Selection
uses the first known player other than the instigator, with no RNG draw.

The Linux symbol list under `c6-re/artifacts/linux-unit-activation-managers`
and the pinned XP2 instructions establish the callbacks, sort and lookups.
