# Unit requirements

The branch and
callback behavior comes from the pinned Linux XP2 disassembly.

## Great Person class

The class check at `0x23b5960` returns `NotMet` for a matching unit type awaiting individual assignment. Other unassigned unit types return `NeverMet`. Once the unit is a Great Person, the stored class selects `AlwaysMet` or `NeverMet`. The listener reevaluates the subject on a matching component ID, ignoring the individual argument. [Direct creation](great_grants.md) and grants dispatch this signal.

## Movement and ownership

Emergency territory uses the subject unit's
actual location and excludes its own territory.

A formation needs more than one member. The levy
callback has no filter. An ordinary movement callback compares player,
component type and full unit ID, including the generation.

FriendlyCity selects domestic cities. Its default selects foreign
cities. Water at `0x2398180` gates both shallow water and coastal land.

## Constant checks

Type, promotion class and tag can use the context player's side of a
proposed combat if the subject lacks a unit interface. Type accepts
the requested unit or its owner's replacement. At `0x23989ae` the
Invert argument suppresses a successful comparison. A mismatched
type still yields NeverMet. Era lookup shares the prerequisite chronology and
all-era fallback used by combat rewards.
