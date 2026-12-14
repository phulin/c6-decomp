# Linux XP2 plot views

The [function records](functions/plot_views.tsv) cover 100 distinct addresses.
All 55 previously unrecorded plot instance and city attribute entries from the
local worklist have direct calls in [the tests](../tests/GameCore/Map/Plot/Instance.cpp).

## Live state

[Instance](../include/GameCore/Map/Plot/Instance.hpp) borrows a terrain builder and a dense
map plot. It reads area identity from the builder's area table and landmass
identity from the city's landmass size table. Supply the current per-plot
region pointers as the third argument for region queries. Rebind the span
after reallocating the owner array. Area adjacency needs assigned areas for
all visited plots. Nearest-land search scans signed axial deltas in ascending
order and checks the distance to the wrapped result, with the center first.

Plot initialization returns an identity with signed 16-bit coordinates. The
caller provides the index and owns geometry. The routine resets the corresponding
plot layers, including route and region data when bound. It detaches the city
attribute handle without recycling it. Use it while populating plot storage,
before attaching subscribers or creating occupants. It does not rebuild area
totals, free a feature layout or remove an effect subject. The native mask
preserves the valid-found-location bit. That state stays outside these layers.
The version query returns six. The [map stream](map_stream.md) restores these layers from saved records.

The [founding world](found_city.md) keeps the sparse handle and attribute
values on the owning tile. Invalid handles read the reserved default.
Deallocation removes a live plot yield effect before recycling the handle.
A district component ID is independent of the resolved district definition.
Supply district keys, player mappings and district spans for ID queries.
Updating a reflected key invalidates stale resolved pointers. The caller
must bind the new district and yield effect before querying them.

Owning and working IDs share one signed player byte. A worker lookup follows
the working city's occupied roster slot, including a stale generation with
the same slot. It converts the plot location to an index relative to the
city's current center, even when a [city yield](city_yield.md) plot list
is bound. Worker counts are signed and only a positive count qualifies
as worked.

## Map queries

The [terrain builder](terrain.md) stores three local river and cliff edges.
River reflection copies the local flows and crossing data, clearing the
three opposite edges. Clockwise flow checks read the neighbor on those
opposite edges. A river connection tests the two crossings flanking the
requested direction. Fresh water rejects water, impassable terrain and
mountains, then checks the river count and a radius-one search including
the center. Supply initialized lake sizes and feature flags.

The feature view borrows a plot even when its feature type is absent.
Direction reads the keyed property if supplied, then the terrain builder's
optional direction. Keep those inputs consistent when using both. Terrain
class queries use the supplied primary-class vector. Hills come from terrain
definitions and rough ground also uses the supplied rough-feature bit.
Resource setters narrow to an unsigned short. The [harvest manager](harvest.md)
retains responsibility for resource absence, deposit counts and notifications.

## Evidence

The pinned Linux XP2 symbols, disassembly and debug field types supplied the
control flow and widths. The jump tables at `0x2f6b1b8` and `0x2f6b1d0`
determine the flow and crossing tests. Research in the supplied
`c6-re/evidence/linux` directory includes `plot-versions.json` and
`city-attribute-default-invariant.json` for initialization and sparse defaults.

[The purchase test](../tests/GameCore/City/Founding.cpp) compares the eight post-purchase
plot domain masks, yield effect IDs and owning city keys against
`city-plot-purchase-territory-after-63283.json`. It uses synthetic land and
worker inputs. The remaining direct tests use synthetic state, including the
direction tables, seam traversal and count overflow. No original engine or
live RNG comparison ran for this change.
