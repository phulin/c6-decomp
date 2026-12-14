# Combat members and results

The [Linux XP2 function records](functions/combat_results.tsv) cover the
shared result object in [combat_results.hpp](../include/c6/ranged_operations/combat_results.hpp).
It is part of `c6::ranged_operations`, alongside the unit and district bindings
used by melee, ranged, religious and air orders.

## Binding and identity

Use `SetUnit` and `SetDistrict` when changing participants. The caller keeps the
actor, its starting unit and its operation state, or the district with its live
damage counters, in scope through resolution. Each setter writes its borrowed
pointer, then copies the component ID and location into that slot. The
unit identity comes from the starting unit. For districts, the site supplies the
resolved owner and the turn district supplies the full instance ID.

The two pointers are independent. The last assignment determines the member's
identity, including assignment of a null pointer. Null clears that identity to
owner −1, component type zero, ID `UINT32_MAX` and an invalid location.
`ClearSupportMembers` applies this to the anti-air unit and then the interceptor,
leaving each member's flags and accounting intact. The simulator's existing
generation overloads also clear the other defender pointer when switching
between a unit and a district. Use fresh results for independent orders.

`GetCombatMember` and `EditCombatMember` accept slot indices 0 through 3 in
attacker, defender, interceptor and anti-air order. They return null for other
indices. The corresponding location query returns an invalid plot in that case.
Pass valid slots to the remaining indexed operations. A separate list has 50
damage records and a signed count capped above at 50. The records are
initialized here. Their population is outside this reconstruction.

## Reading results

* The [combat requirement](combat_requirements.md) for a recorded unit death
  checks the defender first. The member retains its original owner across
  capture. The opposing-unit kill requirement reads the bound live units.
* Use the member's signed damage, maximum HP, experience and strength getters.
  Their setters retain the low 16 bits. Era and subtype values keep 32 bits.
  Combat formulas use Q8 until the result is recorded. For example, the melee
  district path at `0x28d0624` records damage dealt by the district and at
  `0x28d0665` records the same value as damage taken by the attacker.
  The melee and ranged unit generators round their modifiers after
  calculating damage. Religious combat first drops the fractional part.
* Member flag zero is set before the unit retreat search. The remaining
  members can receive corrected damage credit even on a rejected dispatch.
  The [city strike adapter](city_range_attack.md) keeps its own compact view.
  It uses the attacking member's outer HP when routed through shared results.
* The default result enables retaliation. Both combat and defense types start
  unset. The native member constructor at `0x28e3d60` leaves the two strength
  words untouched. This implementation uses zero before the first write.

## Evidence and limits

The damage research in `c6-re/docs/linux-combat-kernel.md` describes the
underlying arithmetic. Member widths, defaults and call order here come from
the pinned Linux XP2 ELF, including constructors at `0x28e2eb0` and
`0x28e3d60`, binding at `0x28e31d0` and `0x28e3910`, and the retreat loop
at `0x28cdfd2`. Tests use synthetic participants and reference existing
operation fixtures. There is no new live comparison. Preview text, presentation,
special payload handling and variant-map serialization are outside this work.
