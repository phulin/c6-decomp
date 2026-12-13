# Sequential hotseat driver

Use the [game commands](../README.md#sequential-hotseat-in-game-mode) or
pass a `GameSession` to `game_command`. A successful `hotseat` command
consumes the two starting city entries and creates stable city records in
their owners' rosters. Read those records through `capital`, player managers
through `player` and scheduler state through `turns`. No session state is
serialized.

## Scenario and boundaries

The local scenario has one sequential phase, two human majors and two
cityless slots for Free Cities and Barbarians. It uses a 44×26 horizontal
cylinder. Each capital starts with fresh water, a Palace, a center and
two workable plots. Each capital tracks all 37 positions within three rings.
Culture expansion ranks live plots, transfers ownership and reassigns workers. The map, terrain rows, faith per population, civic costs
(3 and 7), technology costs (5 and 8), prerequisites and building rows are
synthetic inputs. The starting city IDs must be distinct and exclude the
invalid ID 4294967295.

* `step` calls the [scheduler](turn.md) or drains the [message queue](messages.md).
  Activating a human and reaching the first decision are separate updates.
  A ready human or an NPC awaiting input rejects another update.
* Human orders require readiness. Technology and civic choices check graph
  eligibility, then use player operation requests. Building orders use the
  live city cache with both preview and execution checks. XP2's preview
  checks missing research. The execution path alone can let such a request
  reach the queue and then discard it. These admission checks are local.
  Packets use the same receiver and live owner during delivery.
* Citizen and focus orders use the [city command](city_commands.md) cache and
  message receiver. The driver restricts targets to the active capital and
  plots with capacity in the preview. XP2 itself can accept a location that
  leaves the workers unchanged. Focus settings belong to each city and feed
  both worker reallocation and subsequent growth. The `plots` query uses the
  same live list and includes the center with zero worker capacity.
* Gold purchases go through the [city purchase handlers](purchase.md).
  The land list reflects adjacency, ownership and the owner's research.
  The driver checks the requested plot and balance before broadcasting.
  The receiver checks affordability again before debiting the treasury.
  Bought plots become workable immediately and do not raise the culture
  expansion threshold. The Monument and Granary each use their own cost.
* A human end request runs through the completion receiver, including the
  forced overflow hook. Research, civic and production blockers refresh
  after activation and orders. They do not veto the raw completion message.
  This follows the dispatch boundary in `c6-re/docs/linux-turn-progression.md`.
* For slots 62 and 63, `end` supplies one external choice. The first NPC
  update queues a completion. It remains pending through the scheduler's
  retry loop. A later `step` delivers it. The external work count represents
  that outstanding request. No policy chooses or injects an end turn.
* The world runs through `WorldTurnManager`. Every player has a
  `city_transfer::Roster`, `PlayerUpkeep`, notification binding and completion
  queue view. First activation calculates score and reads science, gold,
  culture and faith from live [city yields](city_yield.md) before [city
  activation](city_turn.md). Growth can change workers, religious pressure
  and subsequent yields. Border choices draw from the gameplay stream.
  The round-end game completion goes through the same queue.

The scenario has no units, city transfers, active diplomacy, trade routes,
disasters, Congress, world era progression or built-in decisions. Optional
managers without scenario data and outside event subscribers stay unbound.
It does not generate a map, initialize a full match or load stock rule tables.

## Evidence

The two [native accessors](functions/hotseat.tsv) return the existing
research and civic queues by reference. The pinned Linux XP2 ELF returns
the addresses of the members at offsets 0xc8 and 0x3f0 respectively.
The session, command syntax and scenario bindings are local code.

`tests/game.cpp` checks 15 turns of computed gameplay, including 30
border choices, completed buildings, research and civic progression,
worker locks on newly acquired land, focus changes, rejected orders and
forced overflow cleanup. A second scenario sets treasury balances to test
purchase thresholds, changes in land prices and building unlocks after
research. These are synthetic checks.
`tests/turn.cpp --trace` compares this driver with both existing fixture
passes. `tests/turn.py` compares the resulting scheduling fields at 54
boundaries to the pinned six-round Plantation captures. The capture checks
neither city and player values nor the scenario's RNG sequence. No engine
was run.
