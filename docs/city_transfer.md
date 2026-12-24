# City transfers and captured-city decisions

The adapter at `0x28bcb40` wraps three pointers as iterators and returns
the output end after forward move construction.

[Dark age losses](eras.md) can call the
same function.

## State and call order

The source manager reads the current owner, raw occupation and previous
occupant before signaling the loss and notifying the owner. The transfer
signal carries the old city, recipient and transfer type. [History](history.md)
checks the source roster while it still includes the city, before the
[Free Cities](npc.md) callback. The manager saves the old name, foundation turn,
original ownership, capital history, population, center damage, buildings,
religion, accumulated identity and purchased plots. An adjacent dominant unit
can add twice the required religious pressure to the saved copy.
The transfer scan checks each direction, layer and unit until the first
match.

The old city leaves its player's store. A lost capital moves to the first
largest eligible city in roster order. The occupancy scan against the target
runs before [creation](found_city.md) in the receiving player's store. A new
city ID belongs to its recipient, so the numeric ID alone need not change.
A second occupancy scan after the rebellion concerns the owner before
occupation. Both scans use the raw flag even if the former owner ignores
occupation penalties. Capital selection honors the exemption.

Cultural transfer copies the accumulated influence rows, clears the pending
target and assigns the configured Q8 loyalty. The placement call uses reason
6. Tile expulsion uses reason 5 for each other living major. Trends update
before improvement restoration and religious follower recomputation. The
recipient city records who it just rebelled from before the post-transfer
signal. A human gets a notification. AI disposition selects rejection for a
non-permanent ally and keep otherwise. The shared city command manager
requires an active recipient and permits strategic commands only in the
appropriate phase. An inactive AI retains its pending flag.

Reject transfers
again to the first living Free Cities player, preserving the rows and marking
the rejecting player ineligible.
Third-party notifications use the original pair of players to decide whether
Free Cities were involved and the final city to identify the location and ID.

## Moving and losing a capital

The pinned Linux XP2 body at `0x28bbff0` selects the last capital building
in definition order. It requires that definition, a current capital and a
destination. It saves the source slots, removes the palace, clears capital
status, places the building in the destination and reports placement.
For each occupied slot from any saved capital building it tries to move
the work and reports the attempt even when capacity runs out. It then
unassigns visiting governors of other living majors. The original-capital
search covers all ever-alive owners. After clearing that flag the manager
copies the destination plot's continent to the owner and marks the new
original capital.

`DestroyCityAndMoveCapital` at `0x28bc540` snapshots the works and capital
flag before removing the city. A lost capital uses the population-based
successor path below. District destruction at `0x28bc3c0` dispatches city
centers to ordinary city destruction, other attached districts to city
removal and orphans directly to the player's slot store. This last branch
has no city cleanup or district-destruction signals.

## Transferring city contents

The XP2 transfer at `0x28ba390` takes two building snapshots. It first saves
Great Work slots for relocation. After it removes owned improvements it
copies the current buildings, slots and extra slot counts.

The recipient gets fresh [city culture](tourism.md#culture-lifetime).
Placement calls `DoFoundCity` at `0x28bd549` to acquire the founding ring.
Restoring the saved purchases at `0x28baf24` updates owners, workers, plot
effects and domains. It leaves the culture counters alone. The distant
purchase adds none. Modifiers applied to the recipient during initialization
survive the transfer. The old city's stored culture, expansion history,
tourism modifiers and Great Work yield bonuses end with that city.

The second snapshot uses the [building copy constructor](functions/city_components.tsv)
at `0x28638e0`. It copies the location, pillage flag, era, supported unit
count, Great Work buildings, extra slots and name overrides. Its ordinary
yield modifier and change lists start empty.

The pinned XP2 disassembly extends the seven-field summary in
`c6-re/evidence/linux/city-capture-annotations.json`. Within the recorded
`0x9e` bytes of `CopyBuildings`, the call at `0x28648ff` and the tail
jump at `0x2864919` both resolve to the yield vector move assignment
at `0x28695f0`. The two moves replace the recipient's ordinary modifier
and change lists with the snapshot's lists.

City creation takes the building count from `capital_buildings` and
applies `unit_building_prerequisites` in definition order. Reset keeps
extra-slot grants.

The source's typed property map is saved before destruction. At
`0x26ac370` the transfer manager looks up only `0x64a77ab9` and overlays
that entry on the new record if present.

A lost original capital triggers two notifications when its owner was the
founder. After selecting the replacement capital, `0x28bbdf0` tries each
occupied palace slot in order against the replacement city's available
slots. The native append at `0x28bbfa4` also executes with no successor or
with no compatible slot. All these work IDs leave the recipient's copy.
Works in a replaced building take a different path. XP2 removes each
work and offers it to the recipient's cities in roster order.

Only completed non-center districts enter the transfer list. A wonder
district needs a completed wonder at its plot. Destruction invokes the
placement subscriber on the original districts and on owned improvements
still present. Transfer then invokes it again after deletion, first for
saved improvements, then for saved districts. Both calls use the old
component IDs and coordinates. The native constructors initialize coordinates and
component IDs. At `0x1fe21f0` the initial component has owner −1, tag 0
and ID `UINT32_MAX`. Local scalar defaults are overwritten before transfer
reads them. Standard vectors provide storage and reallocation.

The reverse loop at `0x28bcbf0` calls move assignment
from the end toward the start. Its caller at `0x28bc9b7` ignores the
return register. The intermediate entries `0x28bcab0`, `0x28bcbd0`
and `0x28bcbe0` consist only of consecutive tail jumps into this loop.

## Base command and expansion dispatch

The base Destroy methods at `0x2819cc0` and `0x2819cd0` are available
for direct calls. The first always permits the request. Given parameters,
the second clears only JustConqueredFrom before the command report. A living Free Cities
previous owner takes the ordinary occupation branch. A rejected transfer
skips occupation. Liberation leaves the new city's liberator field unset.
The base handler has no rebellion decision or loyalty callback on Keep.
The registered expansion dispatcher continues to use the XP1 override.
The base switch and jump table were checked in the pinned disassembly
against `c6-re/evidence/linux/city-capture-aftermath-source.json`.

## Captured-city decisions

[City command messages](city_command_requests.md) resolve the live city at
delivery. The XP1 Destroy override used in XP2 clears both pending markers,
runs the local command report and dispatches by either encoding below.
Missing parameters skip this work. An unknown directive still clears the
markers and runs the report. The extra CanStart check applies only to the
number 4, which requires a pending rebellion and a valid first Free Cities
ID. Even a hash-form Reject with no living Free Cities reaches the prefix.
The separate `CanRaze` and `CanLiberateCityTo` rules govern choice eligibility.
The handler itself never calls them.

| Number | Hash | Action |
| --- | --- | --- |
| 0 | `0x648b5609` | Liberate to the founder |
| 1 | `0x33ada40c` | Liberate to the owner before occupation |
| 2 | `0x029a5a40` | Keep |
| 3 | `0x880500fc` | Raze |
| 4 | `0xaac25ec0` | Reject |

For Keep after combat, the previous owner's life and civilization level
select the occupation signal. A living non-Free Cities owner or the
permanent occupation rule selects CityOccupied. The raw flag comes from
war status, which requires a valid living opponent. The occupier's cache
is then set true even at peace. LastCityOccupied bypasses both writes.
Both paths try to expel foreign units with reason 5, then recalculate
loyalty trends. The territory callback receives the
foreign player first. The loop returns the last expulsion result.

Both liberation choices transfer the city, then expel the liberator from
a major's territory or from a non-major's city tile with reason 2. The new
city records its previous owner and liberator and clears occupation.
The liberator increments its counter before the CityLiberated signal.

Combat and liberation transfers apply the captured damage percentage to
the new center's maximum hit points.
Only combat reduces population. A nonzero city manager percentage overrides
the global floating-point loss fraction. The result has a floor of one. Combat resolution and the decision to offer
these actions remain separate.

Raze increments a counter for the owner before occupation and signals
CityRazed while the record is live. Non-transfer destruction signals spy
displacement and calls the registered [park manager](culture_operations.md)
before placement cleanup. Without the manager it dispatches `remove_parks`. Placement teardown invalidates the city location, clears the queue,
removes buildings in definition order, destroys districts from the back
of the roster and clears remaining improvements. After both removal
reports it releases plot effects and owners in descending plot order.
At `0x28bd9d6` the coastal center needs surviving city attributes before
domain recalculation. Ordinary ownership release frees the attributes. After removal, layer-zero sea units try the first water tile in
ring order below the friendly stacking limit.
An unsuccessful search requests delayed death through the bound lifetime
manager, falling back to the founding manager's delayed removal.
Both the command manager and the message update the original owner's
[blockers](blocking.md), even after removal.

## Managers

* Apply further policy, diplomacy, contact, governor and
  pressure inputs to the transfer world's live players and context.

The referenced completion
and border objects must survive the city update. The roster forwards movement reports to
the starting grants reporter. The activation test updates two cities, changes
the first transfer target during the second city update, and checks the
recipient roster before resource maintenance and the unit movement reset.

## Evidence

The Linux research notes and native probe sources under `c6-re` did not
provide a recorded rebellion. Control flow comes from the pinned Linux XP2
binary identified in [HANDOFF.md](../HANDOFF.md), checked against the local
function and edge inventories. The XP1 Destroy override is registered in
XP2. The jump table at `0x2f18aa0` and comparisons in `0x2820030` give the
directive mappings above. The assignment at `0x28947b6` initializes the pre-occupation player
from the new owner. Loyalty defaults come from the expansion global parameters. Additional plot acquisition and external
subscribers may use RNG.

Both `before-random.bin` and `after-random.bin` have seed 3853515706,
609 calls, zero resets and sync byte 1. No complete save or draw trace was compared.

The city store uses the founding manager's recycled slots. No native transfer trace was available. The city build AI step only dispatches a signal.
The building store models location, era, pillage, supported units and
Great Work slots. Only the four supported transfer hashes are accepted.
If recreation fails, transfer leaves the source removed and returns null.
The blocker callback uses the command recipient saved before rejection
destroys the intermediate city.

## Player building replacements

`AdjustPlayerValidBuilding` resolves both definition names in collection order.
The player can have repeated instances of a replacement. A different pair that
shares exactly one endpoint is rejected. Removing one instance refreshes the
effective mapping and reports the change even when the pair was absent.

When the mapping changes, each owned city cancels the outgoing building order
or saves occupied Great Work slots and attempts a rebuild. The rebuild checks
the outgoing type's current mapping again. Expiring an override can therefore
leave a finished replacement intact. The fallback visits every other eligible owned
city and continues after successful placement.

## Conquest requirements

A successful city capture emits `city_conquered` after transfer and before
the new owner chooses a disposition. The player requirement listens to this
event. The team requirement also listens to cessions and returns. Both check
the previous and current owner. Captured cities count when the original owner
differs and was neither a major player nor a barbarian. This also counts a
Free Cities origin. If no minor player has ever lived, the result is
`NeverMet` regardless of the configured threshold.
