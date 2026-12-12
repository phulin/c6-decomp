# City-state quests

The player and world have different responsibilities. `PlayerQuests` borrows
a stable `influence::Player`, holds the archive ID and delegates the two
eligibility queries. Its turn and reset methods do nothing. `quests::Manager`
keeps the lifetime assignment count and borrows the current and completed
vectors in `world::Quests`. The existing world turn archives state 2 and
discards state 3 in vector order. State 1 is active.

## Binding and event order

Construct `Manager` with the world's quest storage, gameplay `Random` and
`influence::EnvoyEffects`. Give `Initialize` the quest kinds in live definition
index order. This resets history, so use it before restoring saved state.
Keep `assigned` separately from both vectors, since cancelled assignments
consume IDs. Populate `players` by ID, bind each `quests.Initialize` to its
owner and bind each actor's `influence` to its live influence component. Keep
the current turn, ever-alive order, contacts, wars and recipient blocks current.

The host delivers signals. `meeting_signal` and `era_signal` record the
manager's subscription choices. Outside World Builder, a game with GameEras
uses `OnGameEraChanged` and one without uses `OnPlayerChangeEra`. Deliver
`OnPlayersMet` after contact is visible. For wars and player destruction,
deliver the base callback once per registered kind, in the registration
order listed in `Kind`. Technology and civic acquisition each have separate
unit-upgrade and boost subscribers. The unit subscriber runs first in stock
registration order. Deliver the boost event before any acquisition it causes.
`TestBoosts` binds the technology subscriber to `ResearchEffects::dispatch`.
The existing culture trigger needs external event delivery.

Attempts scan completed history for the directed pair, excluding only the
type with the strictly latest completion turn. A tie keeps the first record.
One active quest blocks the pair. A nonempty list always draws once, using
the low 16 bits of its length as the bound. Selection increments the counter
before passing the old ID to start. Start rechecks eligibility and reports
before insertion. A failed second check still appends a blank record.
Completion writes the turn, reports, notifies and calls the actor's free
envoy path. An influence rejection leaves the quest completed. Cancellation
sets state 3 and reports without changing the completion turn. Only the
technology boost handler restarts its scan on successful completion.

| Kind | Eligibility and outcome |
| --- | --- |
| Convert capital | Store the actor's founded religion if the client has a capital with a different majority. A matching capital religion change completes it. |
| Send trade route | The actor must have zero outgoing routes to the client. Only that direction completes the quest. |
| Clear camp | Scan radius five around the capital. A matching nearby clear by the actor completes it. Otherwise rescan after the destruction and cancel if none remain. |
| Train unit | Require positive combat, ranged combat or bombard, trainability, matching prerequisite era and no available upgrade. Recheck upgrades after any tech or civic acquisition. |
| Zone district | Check zoneability, specialty, prerequisite era and floating maximum per player. Completion uses district owner and type. |
| Eureka and inspiration | Require a matching era, boost definition, and neither acquisition nor previous boost. A boost completes and acquisition alone cancels. |
| Recruit Great Person | Require earnability with spawn checks and an available person through the next era. Matching recruitment succeeds before the class availability check. Otherwise exhaustion cancels it. |

Unit, district, technology, civic and Great Person quests each draw a second
time for the target, in definition collection order. The remaining kinds
have no target draw. Conversion stores the religion directly.

## Evidence and limits

The local Linux notes `linux-player-gpp-influence-quests-wmds-review.md`,
`linux-first-contact-consumers.md` and `linux-player38-post-stats.md` in
`/home/phulin/c6-re/docs` describe player ownership, first contact and
quest record fields. The [function records](functions/quests.tsv) map
direct tests to the pinned XP2 library identified in [turn.md](turn.md).
Instruction and relocation checks include the gameplay RNG delegate
at `0x1fe5240`, the eight registration calls starting at `0x26a738a`
and the two era signal targets at `0x26a751d` and `0x26a7576`.
The eight reward implementations at `0x2c96100`, `0x2c967a0`, `0x2c96f70`,
`0x2c97a70`, `0x2c98480`, `0x2c99380`, `0x2c99ce0` and `0x2c9a520` all call
`GiveFreeTokenToPlayer`. The shared reward method records one representative
address. The tests use synthetic inputs. No live or captured quest comparison
was run.

Manager initialization is partial. Supply a dense collection of distinct
known kinds, with definition hashes and references already resolved. Signal
handles, object allocation, synchronization, archive serialization and
automatic cross-manager delivery are external. Reports and notifications
are synchronous hooks. Keep the current vector stable in those hooks.
Notification text, map markers and UI are outside scope.

The caller supplies outgoing route counts (default zero), unit and district
definitions and per-player eligibility, era references, religion and
capital state, and map improvements after destruction. Use in-bounds map
coordinates. Borrowed technology, civic and Great People managers supply
their respective queries. Missing managers disable those candidates.
Unknown tech and civic prerequisites cannot unlock an upgrade. Player IDs
must index the 64-player roster. A missing bound owner or missing actor
influence during reward is a host configuration error.
