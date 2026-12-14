# City transfers and captured-city decisions

[Player::TransferCityByCulturalIdentity](../src/GameCore/City/Transfer.cpp) handles the
deferred city ID after activation. [Dark age losses](eras.md) can call the
same function. The native addresses and direct tests are listed in
[city_transfer.tsv](functions/city_transfer.tsv).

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
match. The bound unit store supplies IsDominantOnConquer by default.
A supplied `effects.dominant` overrides that query. Synthetic records
missing a unit are skipped.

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

Keep clears accumulated influence on a cultural transfer and signals the
recipient and new city before recalculating loyalty trends. Reject transfers
again to the first living Free Cities player, preserving the rows and marking
the rejecting player ineligible. The caller then looks up the city by plot.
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
original capital. District and project completion can use this path when
the placement and transfer worlds are connected. Explicit queue handlers
take precedence.

`DestroyCityAndMoveCapital` at `0x28bc540` snapshots the works and capital
flag before removing the city. A lost capital uses the population-based
successor path below. District destruction at `0x28bc3c0` dispatches city
centers to ordinary city destruction, other attached districts to city
removal and orphans directly to the player's slot store. This last branch
has no city cleanup or district-destruction signals.

These paths use the pinned disassembly and synthetic C++ tests. The tests
check event order, slot limits, governor changes, roster updates and
unchanged gameplay RNG. No original-engine comparison was run for them.

## Transferring city contents

The XP2 transfer at `0x28ba390` takes two building snapshots. It first saves
Great Work slots for relocation. After it removes owned improvements it
copies the current buildings, slots and extra slot counts. Supply
`world.culture` and use `world.GreatWorks(city)` to access either the
[production](production.md) binding's slots or the city's local store.
Use matching capital flags in the founding and building definitions.

The recipient gets fresh [city culture](tourism.md#culture-lifetime).
Placement calls `DoFoundCity` at `0x28bd549` to acquire the founding ring.
Restoring the saved purchases at `0x28baf24` updates owners, workers, plot
effects and domains. It leaves the culture counters alone. In the synthetic
transfer test, six ring annexations count toward the new total. The distant
purchase adds none. Modifiers applied to the recipient during initialization
survive the transfer. The old city's stored culture, expansion history,
tourism modifiers and Great Work yield bonuses end with that city.

The second snapshot uses the [building copy constructor](functions/city_components.tsv)
at `0x28638e0`. It copies the location, pillage flag, era, supported unit
count, Great Work buildings, extra slots and name overrides. Its ordinary
yield modifier and change lists start empty. The destination keeps its city
binding and its city-state, feature and wonder adjustments.

The pinned XP2 disassembly extends the seven-field summary in
`c6-re/evidence/linux/city-capture-annotations.json`. Within the recorded
`0x9e` bytes of `CopyBuildings`, the call at `0x28648ff` and the tail
jump at `0x2864919` both resolve to the yield vector move assignment
at `0x28695f0`. The two moves replace the recipient's ordinary modifier
and change lists with the snapshot's lists. Direct synthetic tests cover
both empty and populated lists, name and slot ownership, and replacement
era propagation.

City creation takes the building count from `capital_buildings` and
applies `unit_building_prerequisites` in definition order. Reset keeps
extra-slot grants. It clears the supplied live work and yield lists.
The citizen component starts with all 37 city indices and resizes the
focus lists while retaining existing flags. A supplied command focus span
overrides the city's focus. With building production bound, `RefreshViews`
updates wonder counts for loyalty and the wonder flag for religion,
including pillaged wonders. Call it after changing those buildings.

The source's typed property map is saved before destruction. At
`0x26ac370` the transfer manager looks up only `0x64a77ab9` and overlays
that entry on the new record if present. The optional `save_properties`
hook can supply additional host effects. Nested maps use the shared
storage model of [plot properties](plot_yield.md). The direct transfer
test checks scalar values, missing keys and unrelated recipient entries.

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
component IDs and coordinates. Live districts supply the full owner-slot
identity separately from the combat binding. External rows without IDs
can use a combat ID. The two transfer entry types preserve their source
values during a move. The native constructors initialize coordinates and
component IDs. At `0x1fe21f0` the initial component has owner −1, tag 0
and ID `UINT32_MAX`. Local scalar defaults are overwritten before transfer
reads them. Standard vectors provide storage and reallocation.

The [range tests](../tests/GameCore/City/Transfer.cpp) separately exercise the
improvement snapshot operations. The adapter at `0x28bcb40` wraps
three pointers as iterators and returns the output end after forward
move construction. The simulator uses C++ uninitialized move for that
iterator operation. The reverse loop at `0x28bcbf0` calls move assignment
from the end toward the start. Its caller at `0x28bc9b7` ignores the
return register. The intermediate entries `0x28bcab0`, `0x28bcbd0`
and `0x28bcbe0` consist only of consecutive tail jumps into this loop.
They have no separate implementation or coverage credit. These range
tests are independent of the ordinary vector's allocation strategy.

Bind the recipient's production, [district placement](district_placement.md)
and [wonder](wonders.md) managers during `Simulation::FoundCity::Step::initialized`.
Supply the district capture-removal set and first resolved base district
for each replacement. District reconstruction checks duplicate restrictions,
recipient replacements, base fallback, eligibility and creation success.
The new district receives the old cost and pillage state before placement
and damage. Intact canals also enable sea passage on adjacent city tiles.
The building pass filters capital and lost prerequisite buildings, transfers
locations and eras to replacements, signals construction with the transfer
flag, publishes plot reports, restores pillage progress and sets wonders.
Bind the live improvement builder for eligibility, owner-list and visibility
updates and the pillage manager for repair, resource and appeal subscribers.

## Base command and expansion dispatch

The base Destroy methods at `0x2819cc0` and `0x2819cd0` are available
for direct calls. The first always permits the request. Given parameters,
the second clears only JustConqueredFrom before the command report.
Its switch recognizes liberation, keep and raze. A living Free Cities
previous owner takes the ordinary occupation branch. A rejected transfer
skips occupation. Liberation leaves the new city's liberator field unset.
The base handler has no rebellion decision or loyalty callback on Keep.
The registered expansion dispatcher continues to use the XP1 override.
The base switch and jump table were checked in the pinned disassembly
against `c6-re/evidence/linux/city-capture-aftermath-source.json`.
Tests use synthetic directives and injected event observers.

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
loyalty trends. Supply current war, alliance and open-border data through
`Diplomacy::relations`, permanent alliances through `permanent`, and border
enforcement through `enforce_borders`. The territory callback receives the
foreign player first. The loop returns the last expulsion result.

Both liberation choices transfer the city, then expel the liberator from
a major's territory or from a non-major's city tile with reason 2. The new
city records its previous owner and liberator and clears occupation.
The liberator increments its counter before the CityLiberated signal.
For a dead recipient, `RefreshViews` keeps its identity available for
ownership queries outside living-player pressure iteration. Bind
`Step::liberated` to [OnCityLiberated](elimination.md) for revival.
The test in [Elimination.cpp](../tests/GameCore/Player/Elimination.cpp) follows delivery
through revival, palace creation and the refreshed living roster.

Combat and liberation transfers apply the captured damage percentage to
the new center's maximum hit points. Bind the recipient's
`city_rules[id].buildings` to preserve outer damage with urban defenses.
Only combat reduces population. A nonzero city manager percentage overrides
the global floating-point loss fraction. The result has a floor of one.
The caller supplies the completed capture, including previous-owner and
JustConqueredFrom fields. Combat resolution and the decision to offer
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
ring order below the friendly stacking limit. Supply `effects.friendly_count`
for occupied water and starting-grant placement queries for a move.
An unsuccessful search requests delayed death through the bound lifetime
manager, falling back to the founding manager's delayed removal.
Both the command manager and the message update the original owner's
[blockers](blocking.md), even after removal.

## Binding the managers

* Create a stable `Simulation::CityTransfer::World` with the founding world and an
  optional `GameCore::Game::Eras*`. Call `RefreshViews()` after founding or other
  external roster changes. The transfer world must outlive uses of its
  borrowed views by the founding, era and religion managers. Populate the
  initializer's living and ever-living lists, civilization levels, turn
  states and city orders first. The call imports existing loyalty inputs
  on first binding. Apply further policy, diplomacy, contact, governor and
  pressure inputs to the transfer world's live players and context.
* Bind `Simulation::CityTransfer::Player{world, owner}` to the owner's era and turn
  managers. Use `world.FindCity(owner, id)` for activation records. The
  [city turn](city_turn.md) writes its pending target into this record.
  Rebuild any other borrowed city lists, including governor and yield
  views, when a record is removed. Never retain city references across
  a transfer or a rejection.
* Supply diplomatic relations, permanent-alliance flags, visibility, unit
  dominance, improvement legality and the optional Free Cities manager.
  Without these inputs the defaults are no alliance, no revealed third-party
  plot, no dominant unit, unrestricted improvement restoration and no NPC
  effects. A bound NPC manager uses the source city's training and
  construction queries. Other callbacks deliver synchronous subscribers,
  reporting, expulsion, blocking updates and placement effects.

A [player roster](player_containers.md) binds one player's starting grants, live city order,
transfer records, unit store and formations to a player turn manager. Pass
the stable address of `roster.manager` to the scheduler and supply
`roster.city_inputs` for the current city's rules. The referenced completion
and border objects must survive the city update. Supply missing player steps
and reports through the callbacks. The roster forwards movement reports to
the starting grants reporter. The activation test updates two cities, changes
the first transfer target during the second city update, and checks the
recipient roster before resource maintenance and the unit movement reset.

## Evidence and limits

The Linux research notes and native probe sources under `c6-re` did not
provide a recorded rebellion. Control flow comes from the pinned Linux XP2
binary identified in [HANDOFF.md](../HANDOFF.md), checked against the local
function and edge inventories. The XP1 Destroy override is registered in
XP2. The jump table at `0x2f18aa0` and comparisons in `0x2820030` give the
directive mappings above. The assignment at `0x28947b6` initializes the pre-occupation player
from the new owner. Loyalty defaults come from the expansion global parameters.
[Tests](../tests/GameCore/City/Transfer.cpp) use synthetic worlds, including two
successive transfers and a two-city dark age loss. Their ordinary paths
consume no gameplay or map draws. Additional plot acquisition and external
subscribers may use RNG. No live engine comparison was performed.

The archived checks use the original `action` directories in
`c6-re/artifacts/linux-city-keep/native-city-keep-1` and
`c6-re/artifacts/linux-city-raze/native-city-raze-1`. The test
`archived_dispositions` uses a synthetic map populated with selected inputs
from `city-melee-setup.json` and the before rows in `city-keep.jsonl` and
`city-raze.jsonl`. It checks CanStart, both 32-byte command fingerprints,
Keep's retained ID, marker resets and occupation change, and Raze's missing
city. Both `before-random.bin` and `after-random.bin` have seed 3853515706,
609 calls, zero resets and sync byte 1. The tests preserve these endpoints.
The Consider Raze to Research transition uses synthetic notification
priorities and research inputs. No complete save or draw trace was compared.

The city store uses the founding manager's recycled slots. The additional
tests use synthetic definitions and verify relocation without a successor,
building replacement, district and wonder reconstruction, governor release,
coastal domains and improvement ownership. They supply external choices
and check selected subscribers. No native transfer trace was available.
Supply the live governor managers or removal subscriber, park manager or
removal callback, spy effects, unit displacement, resource monopoly
updates, diplomatic grievances and requirement subscribers. Rebind borrowed
city views after removal. The city build AI step only dispatches a signal.
The building store models location, era, pillage, supported units and
Great Work slots. Building names and external yield modifier stores need
host bindings. Only the four supported transfer hashes are accepted.
If recreation fails, transfer leaves the source removed and returns null.
The blocker callback uses the command recipient saved before rejection
destroys the intermediate city. Localized text and presentation are omitted.

## Player building replacements

`AdjustPlayerValidBuilding` resolves both definition names in collection order.
The player can have repeated instances of a replacement. A different pair that
shares exactly one endpoint is rejected. Removing one instance refreshes the
effective mapping and reports the change even when the pair was absent.

When the mapping changes, each owned city cancels the outgoing building order
or saves occupied Great Work slots and attempts a rebuild. The rebuild checks
the outgoing type's current mapping again. Expiring an override can therefore
leave a finished replacement intact. After the Heroes hook, each work goes
into a local slot if possible. The fallback visits every other eligible owned
city and continues after successful placement.

`building_replacements` uses synthetic rules, four cities and a live modifier
subject. The caller supplies the definition names, player rules, production
bindings, report sink and hero naming callback. The test checks queue progress,
extra slots, placement, event order and unchanged gameplay RNG.

## Conquest requirements

A successful city capture emits `city_conquered` after transfer and before
the new owner chooses a disposition. The player requirement listens to this
event. The team requirement also listens to cessions and returns. Both check
the previous and current owner. Captured cities count when the original owner
differs and was neither a major player nor a barbarian. This also counts a
Free Cities origin. If no minor player has ever lived, the result is
`NeverMet` regardless of the configured threshold.

The host binds modifier interfaces and arguments in `ConquestQueries`.
The synthetic tests exercise the live transfer signal, pending capture and
rebellion order, and invalidation for old and new owners and teams.
