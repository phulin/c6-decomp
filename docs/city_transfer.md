# City transfer by cultural identity

[Player::TransferCityByCulturalIdentity](../src/city_transfer.cpp) handles the
deferred city ID after activation. [Dark age losses](eras.md) can call the
same function. The native addresses and direct tests are listed in
[city_transfer.tsv](functions/city_transfer.tsv).

## State and call order

The source manager reads the current owner, raw occupation and previous
occupant before signaling the loss and notifying the owner. The transfer
signal reaches [Free Cities](npc.md) while the source still exists. In the
ordinary land-city path, the manager saves the old name, foundation turn,
original ownership, capital history, population, center damage, buildings,
religion, accumulated identity and purchased plots. Adjacent dominant units
can add twice the required religious pressure to the saved copy.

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

Keep clears accumulated influence on a cultural transfer. Reject transfers
again to the first living Free Cities player, preserving the rows and marking
the rejecting player ineligible. The caller then looks up the city by plot.
Third-party notifications use the original pair of players to decide whether
Free Cities were involved and the final city to identify the location and ID.

## Binding the managers

* Create a stable `city_transfer::World` with the founding world and an
  optional `eras::GameEras*`. Call `RefreshViews()` after founding or other
  external roster changes. The transfer world must outlive uses of its
  borrowed views by the founding, era and religion managers. Populate the
  initializer's living and ever-living lists, civilization levels, turn
  states and city orders first. The call imports existing loyalty inputs
  on first binding. Apply further policy, diplomacy, contact, governor and
  pressure inputs to the transfer world's live players and context.
* Bind `city_transfer::Player{world, owner}` to the owner's era and turn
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

A `city_transfer::Roster` binds one player's starting grants, live city order,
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
XP2. The jump table at `0x2f18aa0` routes directives 2 and 4 to keep and
reject. The assignment at `0x28947b6` initializes the pre-occupation player
from the new owner. Loyalty defaults come from the expansion global parameters.
[Tests](../tests/city_transfer.cpp) use synthetic worlds, including two
successive transfers and a two-city dark age loss. Their ordinary paths
consume no gameplay or map draws. Additional plot acquisition and external
subscribers may use RNG. No live engine comparison was performed.

The transfer manager supports cultural transfer and rejection only. The
loyalty routine separately implements the combat, liberation and fallback
branches. The city store inherits the founding model's fresh allocation
limit. Recycled slot order, non-center district reconstruction, civilization
replacements, wonders, Great Works, detailed improvement and pillage state,
park cleanup and displaced units are incomplete. Governor removal, spies,
resource monopolies, property copying, AI and yield effects require subscribers.
The manager assumes normal successful placement. If recreation fails, it
leaves the source removed and stops safely. XP2's caller assumes success.
The blocker callback uses the command recipient saved before a rejection
destroys the intermediate city. Localized text and presentation are omitted.
