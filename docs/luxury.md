# Player luxury assignment

`GameCore::Player::Resources` borrows the resource definitions in collection order. It owns
the player's [stockpile](stockpile.md) and the ordered list of city ID and resource
index pairs. The definitions-only constructor uses Standard speed and no
consumption rows. For mixed resources, supply the economic rules, consumption
rows and matching definitions to the same player.
Populate `Stock()` by index and pass the owner's cities to `AllocateLuxuries` in
player iterator order. To resolve [growth](growth.md) afterward, supply
`player.GetLuxuries(city.id)` as `sources.amenities.assigned_luxuries`.
Alternatively, bind `sources.amenities.resources` and `city_id` to read the
player's current assignments directly. The allocation pass leaves borrowed
cities and stock unchanged. It clears the previous pairs before reading live
amenities, then calls the player-bound `report_luxuries` hook for event
`0x3f5e7f8d` at `0x2b6ee43`. This includes empty supply and empty city lists.

## Linux evidence

The RVAs refer to Linux XP2 Steam build 15296837, GameCore SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The starting references were `c6-re/docs/linux-plantation-luxury.md` and
`c6-re/evidence/linux/plantation-source/annotations.json`. Direct inspection
of the binary supplied the ordering, arithmetic and query details below.

| Routine | RVA | Behavior |
|---|---|---|
| GetReservedResourceAmount | `0x2b6cff0` | Return the signed count or zero outside the vector. |
| GetResourceAmount | `0x2b6cf70` | Invalid type or channel returns zero. Optionally subtract positive reservations from owned stock only. |
| HasResource | `0x2b6cf50` | Test for a positive amount after reservations. |
| GetAvailableResourceAmount | `0x2b6d030` | Add owned and imported amounts. Channel 2 is exported stock, as seen at `0x2b6d2ff`. |
| IsBannedResource, IsNoCapResource | `0x2b71100`, `0x2b6ffc0` | Test the respective counter for a positive value. Invalid index gives false. |
| ChangeBannedResource, ChangeNoCapResource | `0x2b71140`, `0x2b71190` | Add signed deltas at valid indices. Neither change triggers allocation. |
| Extra amenities per owned luxury or bonus | `0x2b74cb0`, `0x2b74cc0`, `0x2b70470`, `0x2b704b0` | Read or add to each class-specific modifier. Each change immediately requests allocation, including a zero delta. |
| CanAccessResourceForAmenities | `0x2bcc800` | Require positive owned **or** imported stock and no ban. The sum can be nonpositive. |
| GetNumOwnedLuxuries | `0x2b703c0` | Count owned luxury types, including banned ones. |
| GetHappinessInEra | `0x2be30c0` | Nonpositive base gives zero. Missing current or peak era preserves positive base. Economic rules apply the configured loss per chronology step and minimum happiness. Both default to two. |
| AllocateLuxuries | `0x2b6ea90` | Replace the assignment list, one pair per point. |
| GetLuxuries | `0x2b70350` | Count all pairs matching the complete city ID, including repeated types. |

The city score starts with total amenities after clearing the old assignments.
Subtract **all** luxury amenities, including adjacency and local bonuses, then
subtract population demand. Each point assigned increases this score by one.
The initial and subsequent comparisons at `0x2b723a0` and `0x2b73800` both
prefer lower signed scores. Neither uses city ID as a tiebreaker.

For each accessible type, take its era happiness once. With a positive no-cap
counter, multiply it by the available amount instead. Add the class-specific
owned luxury or bonus adjustment once for positive owned stock. Keep positive
signed 32-bit results. Sort by descending points at `0x2b72f00`. Traverse the
cities from the start for each type. Only a no-cap type with more than one
available copy can wrap to the first city, even multiple times. Sort the
cities again after the whole type has been assigned. All arithmetic here uses
the low 32 bits before signed comparisons.

The three sort entry points at `0x2b71e70`, `0x2b729d0` and `0x2b732d0` use
stable insertion through 32 rows. For larger ranges the partition can move
equal rows. The implementation follows the outward scan at `0x2b71f80`, the
median sampling change at 42 rows at `0x2b72310`, and the heap fallback at
`0x2b72480` and `0x2b72680`.

## Checks and limits

- [Function coverage](functions/resources.tsv) counts the four common resource
  queries once. `CheckSharedStock` in `tests/GameCore/Player/Resources/Luxury.cpp` exercises an owned
  luxury, a reservation, a strategic grant on activation and a luxury import.
  The allocation callback reads the same player's stock after each change.
- The archived `c6-re/artifacts/linux-plantation-luxury/native-1/action/`
  records `plantation-{before-build,after-build,after-round}.json` show both
  cities going from one assignment to two and staying there. Amenities go
  from three to four and one to two. In `after-player-0-0.bin` at byte 57132,
  four pairs give Tobacco then Olives, each for city 131073 then 65536.
  Resource hashes match the adjacent rules database's Types table. The stock
  rows at bytes 56272 and 56672 each have one owned copy. The test assumes
  population one in both cities and Palace entertainment in the capital.
- In `c6-re/artifacts/linux-small-city-luxury/frozen-d0cf3157/source/artifacts/native-small-city-luxury-1/action/`,
  `setup-turn0/luxury-setup.json` records one owned Cotton at index 13.
  The sole assignment to city 65536 is visible at bytes 38066 and 38010 in
  `before-player-0-0.bin` and `after-player-0-0.bin` respectively.
- The era constants come from `GlobalParameters` in the Plantation fixture's
  `rules/gameplay.sqlite`. Stock positive-happiness types have no peak era.
  Era loss, scarce supply, modifiers, reservations, bans, overflow and tie
  cases have instruction-derived tests. `CheckHeapFallback` supplies an
  exhausted partition budget with 33 rows and checks tie movement and
  descending supply order. Large ranges and the heap fallback have no native
  comparison. No original engine was run.
- `CheckEvents` binds the cities and chronology in `ResourceEffects`. Stock
  changes report the completed allocation before the amount signal and stock
  report. Player activation reports before park amenities. The host supplies
  subscriber behavior, growth sources and resolved chronology indices.
  Population demand uses `Economic::GetAmenitiesNeeded`. No direct random
  draw appears in the allocation body.
