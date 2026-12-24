# Player district save records

The [district stream functions](functions/district_stream.tsv) follow
the Linux XP2 player operators at `0x2adff90` and `0x2ae00e0`, the
recycled container at `0x2ae3000` and `0x2ae3240`, and the instance
operators at `0x291cd70` and `0x291cf60`. The pinned build's
constructor field names, stream calls and version branches establish
the remaining sequence.

## Loading and ownership

Placement owns
the instances and the player indexes them by low slot with the full ID
preserved. The loader rebuilds city production and yield views, plot
links and derived defense data without replaying construction signals.

Version 8 saves the roster, free building and envoy counters, district
and feature arrays, then creation and unlock rows. The version 15 instance
includes damage, a typed property map, keyed yields, adjacency mirrors,
Great Person points in Q8 and the remaining modifiers and flags.
The instance operator omits appeal changes and the deletion flag.

The [roster reload rules](initialization.md#reloading-a-populated-roster)
apply to both the container and manager. An empty manager stages new nodes
until the component has been read. A populated manager edits its placement
nodes in place. On a capacity change it detaches the old city and plot
views and releases only that manager's nodes in the shared map. New placement nodes
are not gameplay creations.

The container accepts generation and location changes.
It collects destinations before rekeying placement nodes so two occupied
slots can exchange plots. The container rejects
duplicate destinations, conflicts with another manager, inconsistent slots,
wrong map ownership and invalid free lists. Failed populated loads can
leave partial changes.

## Evidence

The district components matched **43,327 bytes across 32 player records**
on the first read and again after reloading the same manager.
Each file has one matching district header. The 25 empty rosters contain
1,228 bytes each. The five one-district records contain 1,683 bytes each.
Both 2,106-byte Campus records contain the same second ID (131073), plot
(19, 11) and cost (63). The completion flag changes from false to true.

These archives have empty property maps and grant vectors.
