# Player district save records

The [district stream functions](functions/district_stream.tsv) follow
the Linux XP2 player operators at `0x2adff90` and `0x2ae00e0`, the
recycled container at `0x2ae3000` and `0x2ae3240`, and the instance
operators at `0x291cd70` and `0x291cf60`. The supplied research in
`c6-re/docs/linux-city-district-state.md` establishes the identity
contract and the first 45 bytes of each instance. The pinned build's
constructor field names, stream calls and version branches establish
the remaining sequence.

## Loading and ownership

Bind `PlayerRecords::district_stream` to use the live player's initialized
`DistrictManager` and [placement world](district_placement.md). Without a
binding the existing player callback handles the component. Supply definition
hashes in collection order, including Great Person classes. The player
reader reaches this component after cities and diplomacy.

Load plot ownership first. Load the [city district ID vectors](city_stream.md)
before the player district records to restore city order. Placement owns
the instances and the player indexes them by low slot with the full ID
preserved. The loader rebuilds city production and yield views, plot
links and derived defense data without replaying construction signals.
The caller supplies building and urban defense inputs via `city_defenses`.
Missing city bindings leave the district available in the player roster.

Version 8 saves the roster, free building and envoy counters, district
and feature arrays, then creation and unlock rows. The version 15 instance
includes damage, a typed property map, keyed yields, adjacency mirrors,
Great Person points in Q8 and the remaining modifiers and flags.
The instance operator omits appeal changes and the deletion flag. The
[property adapter](player_property_stream.md) handles scalars, selected arrays
and nested maps, skips optional key names
on input and emits empty names on output.

The [roster reload rules](initialization.md#reloading-a-populated-roster)
apply to both the container and manager. An empty manager stages new nodes
until the component has been read. A populated manager edits its placement
nodes in place. On a capacity change it detaches the old city and plot
views and releases only that manager's nodes in the shared map. Bind
`unregister_district` to release external references. New placement nodes
are not gameplay creations. Supply any additional external registrations
after loading.

A reused slot preserves omitted fields such as appeal changes and the
deletion flag. The container accepts generation and location changes.
It collects destinations before rekeying placement nodes so two occupied
slots can exchange plots. It rebinds each moved yield record at the same
address, clears the old tile links and rebuilds city and plot views. The
standalone instance reader expects a matching placement unless the caller
supplies the pending position used by the container. The container rejects
duplicate destinations, conflicts with another manager, inconsistent slots,
wrong map ownership and invalid free lists. Failed populated loads can
leave partial changes. Synthetic tests cover moves, swaps, stable borrowed
pointers, retained fields, another player's placement and unsafe overlap.

## Verification

The synthetic tests cover the three container formats, manager versions
1 through 8, instance versions 1 through 15, keyed array defaults, nonempty
grant lists, properties, slot reuse, rejected records, the player stream
binding and unchanged gameplay RNG state. To repeat the offline check, run

```sh
target/cpp/check_district_stream /home/phulin/c6-re/artifacts
```

The district components matched **43,327 bytes across 32 player records**
on the first read and again after reloading the same manager.
The check uses players 0, 1, 62 and 63 in three Granary snapshots and five
Campus snapshots. The first Granary record supplies the definition order.
Each file has one matching district header. The 25 empty rosters contain
1,228 bytes each. The five one-district records contain 1,683 bytes each.
Both 2,106-byte Campus records contain the same second ID (131073), plot
(19, 11) and cost (63). The completion flag changes from false to true.

These archives have empty property maps and grant vectors. The check
covers the district component in isolation. It supplies map ownership,
does not exercise full player restoration and does not compare native
RNG. No original engine ran.
