# Relic creation and Great Work slots

Evidence comes from the pinned [Linux module](../HANDOFF.md), the local [inventory](inventory.md), and the Linux symbol list under `c6-re/artifacts/linux-unit-activation-managers`. The wire notes in `c6-re/docs/linux-player38-post-stats.md`, `linux-city-buildings8-reader.md` and `linux-player-religion.md` distinguish the game list, city slots and player religion state.

## Creation

`Player::GetNearestRelicSlot` visits the relic object's building references in order, then cities in player manager order. It checks the live building location and uses the first empty slot of any type. A pillaged building can qualify. Distance is measured from the building plot to the origin. The first minimum wins. At `0x2b6154b`, an invalid origin returns the first qualifying city without writing either output.

`Culture::AddRelic` excludes every type already present in the game list, even unplaced works. Ordinary sources accept relics without a resolved required governor. Source `0xb8cd57a7` requires both a resolved governor and the city's owner having that governor. Eligible types retain definition order. The delegate at relocation `0x3b1c648` resolves to gameplay `GetRandNum` at `0x1fe5240`. The selector at `0x297aaa0` narrows the candidate count to 16 bits and consumes one draw, even with one candidate. No eligible type or no available site consumes zero draws.

A successful selection appends the type, city owner, turn and source name key to the game list. The new list index goes into the slot. The placement can signal a themed building. The creation signal then receives the definition index, followed by notification `0xae278cfa` with the city coordinates, building and list index. `CreateRelic` reads the slot again after subscribers, then sends event `0x1a71e9f0` with the religion owner, invalid unit ID, city location, building and current slot contents.

## Existing works and slot changes

`Player::AddGreatWork` chooses the first city with a compatible free slot. The city scans its building records and their slots in order. Compatibility uses the resolved slot and object pairs. Explicit placement by slot bypasses compatibility and can overwrite an occupied slot. A negative slot selects the first vacancy in the matching building record. No placement changes the player on an existing game record.

Base slots follow definition order, then positive extra counts follow modifier record order. Changing an extra count by a nonzero delta rebuilds a present building's slots, discarding its old slot references. The game list remains intact. The identity view's work count is refreshed on writes and removal. Automatic theming uses the specified building or a threshold on the total defined and extra slots. Otherwise a single row with a positive multiplier can require unique individuals, different players, matching object types and matching eras.

## State

Theming comparisons that access a first work require a populated collection. No claim is made about native invalid memory accesses.
