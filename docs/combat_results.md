# Combat members and results

The constructors at `0x28e2eb0` and `0x28e3d60` establish the defaults.
The binding code is at `0x28e31d0` and `0x28e3910`. The retreat loop
starts at `0x28cdfd2`.

## Identity

The unit identity comes from the starting unit.

The two pointers are independent. The last assignment determines the member's
identity, including assignment of a null pointer. Null clears that identity to
owner −1, component type zero, ID `UINT32_MAX` and an invalid location.
`ClearSupportMembers` applies this to the anti-air unit and then the interceptor,
leaving each member's flags and accounting intact.

`GetCombatMember` and `EditCombatMember` accept slot indices 0 through 3 in
attacker, defender, interceptor and anti-air order. They return null for other
indices. The corresponding location query returns an invalid plot in that case. The records are
initialized here.

## Reading results

* The [combat requirement](combat_requirements.md) for a recorded unit death
  checks the defender first. The member retains its original owner across
  capture. The opposing-unit kill requirement reads the bound live units.
* Era and subtype values keep 32 bits.
  Combat formulas use Q8 until the result is recorded. For example, the melee
  district path at `0x28d0624` records damage dealt by the district and at
  `0x28d0665` records the same value as damage taken by the attacker.
  The melee and ranged unit generators round their modifiers after
  calculating damage. Religious combat first drops the fractional part.
* Member flag zero is set before the unit retreat search. The remaining
  members can receive corrected damage credit even on a rejected dispatch.
* The default result enables retaliation. Both combat and defense types start
  unset. The native member constructor at `0x28e3d60` leaves the two strength
  words untouched.

## Evidence

The damage research in `c6-re/docs/linux-combat-kernel.md` describes the
underlying arithmetic.
