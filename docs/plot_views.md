# Linux XP2 plot views

The [function records](functions/plot_views.tsv) cover 100 distinct addresses.

## Live state

Area adjacency needs assigned areas for
all visited plots. Nearest-land search scans signed axial deltas in ascending
order and checks the distance to the wrapped result, with the center first.

Plot initialization returns an identity with signed 16-bit coordinates. The native mask
preserves the valid-found-location bit.
The version query returns six. The [map stream](map_stream.md) restores these layers from saved records.

The [founding world](found_city.md) keeps the sparse handle and attribute
values on the owning tile. Invalid handles read the reserved default.
Deallocation removes a live plot yield effect before recycling the handle.
A district component ID is independent of the resolved district definition.
Updating a reflected key invalidates stale resolved pointers.

Owning and working IDs share one signed player byte. A worker lookup follows
the working city's occupied roster slot, including a stale generation with
the same slot. It converts the plot location to an index relative to the
city's current center, even when a [city yield](city_yield.md) plot list
is bound. Worker counts are signed and only a positive count qualifies
as worked.

## Map queries

The [terrain builder](terrain.md) stores three local river and cliff edges.
River reflection copies the local flows and crossing data, clearing the
three opposite edges. A river connection tests the two crossings flanking the
requested direction. Fresh water rejects water, impassable terrain and
mountains, then checks the river count and a radius-one search including
the center.

Resource setters narrow to an unsigned short. The [harvest manager](harvest.md)
retains responsibility for resource absence, deposit counts and notifications.

## Evidence

The jump tables at `0x2f6b1b8` and `0x2f6b1d0`
determine the flow and crossing tests.
