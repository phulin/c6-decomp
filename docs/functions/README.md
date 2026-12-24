# Linux XP2 function records

Each table groups original function addresses by subsystem. The first
column gives a module-relative address in `libGameCore_XP2.so`. For
example, [building completion](building_completion.tsv) records the
construction plot getter and `GameCore::City::BuildQueue::CheckIfBuildingFinished`.

An address can occur in several tables. Count it once when combining
subsystems. The status, test and notes columns describe evidence at
the time of each entry. For current source paths, use
[data/ports.tsv](../../data/ports.tsv). The [full comparison](../../tools/reconstruction/matching.md)
also checks local functions, template instantiations and compiler-generated
members outside the manifest.

The [inventory](../inventory.md) and [call graph](../graph.md) document
the original reachability analysis. The [handoff](../../HANDOFF.md)
identifies the pinned binaries and runtime captures.
