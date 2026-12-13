# Unit requirements

`UnitConditions` shares the plot requirement interfaces and movement
signal. Bind the unit roster, movement components and player relations
before evaluating the leaves. A separate interface check can represent
an embarked receiver whose unit no longer resolves. The tests use
synthetic slots and the live gameplay components. The supplied
`unit_moved_signal_snapshot.py` and `unit_moved_requirements_initial.rs`
identify the embarked and religious city receivers. The branch and
callback behavior comes from the pinned Linux XP2 disassembly.
No engine comparison ran for this batch.

## Great Person class

Supply `UnitConditions::people` and the resolved class argument. The class check at `0x23b5960` returns `NotMet` for a matching unit type awaiting individual assignment. Other unassigned unit types return `NeverMet`. Once the unit is a Great Person, the stored class selects `AlwaysMet` or `NeverMet`. The listener reevaluates the subject on a matching component ID, ignoring the individual argument. [Direct creation](great_grants.md) and grants dispatch this signal.

## Movement and ownership

The adjacency and enemy checks inspect the context unit's location.
The owner and home continent checks compare the context unit's owner
with the subject's plot. Emergency territory uses the subject unit's
actual location and excludes its own territory. The owner test also
refreshes after any non-null plot annexation.

A formation needs more than one member. The formation signal filters
on the subject unit even though the test reads the context. The levy
callback has no filter. An ordinary movement callback compares player,
component type and full unit ID, including the generation.

The religious city check uses the city owning the subject unit's
plot. Its majority must match the unit owner's founded religion or,
when enabled and no religion was founded, the majority of the owner's
cities. FriendlyCity selects domestic cities. Its default selects foreign
cities. Water at `0x2398180` gates both shallow water and coastal land.

## Constant checks

Type, promotion class and tag can use the context player's side of a
proposed combat if the subject lacks a unit interface. Type accepts
the requested unit or its owner's replacement. At `0x23989ae` the
Invert argument suppresses a successful comparison. A mismatched
type still yields NeverMet. The domain and era checks use the direct
unit interface. Era lookup shares the prerequisite chronology and
all-era fallback used by combat rewards.

The [function records](functions/unit_requirements.tsv) map the native
addresses to definitions and direct tests.
