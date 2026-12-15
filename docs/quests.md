# City-state quests

The player and world have different responsibilities. `GameCore::Player::Quests` borrows
a stable `Simulation::Influence::Player`, holds the archive ID and delegates the two
eligibility queries. Its turn and reset methods do nothing. `GameCore::Quests::Manager`
owns the lifetime assignment count and both vectors of `GameCore::Quests::QuestData`.
The world turn archives completed records and discards cancelled records in vector order.

## Binding and event order

Register `Manager::CreateComponent` under `GameQuests` with the gameplay
`Random` and `Simulation::Influence::EnvoyEffects`. Populate `definitions`
with quest hashes in live index order. Component initialization binds the
owner, clears the assignment count and both vectors, registers the quest
objects and subscribes to the game's signals. Restore records afterward.
Keep `assigned` separately since cancelled assignments consume IDs.

The active game exposes the same manager through its component registry.
Player lookups use its allocated roster. Standalone checks scope that
game while supplying the turn, ever-alive list and local signals directly.
Populate `players` by ID, bind each `quests.Initialize` to its owner, and keep
contacts, wars and recipient blocks current. Player upkeep provides the
actor's influence component when available. Supply the component through
the manager's player entry when upkeep is absent.

Initialization resolves all eight names before allocating any quest.
Each registered quest occupies its collection index and owns its signal
subscriptions. Missing stock types resolve to -1 and get no listeners.
The registration helpers ignore negative indices and indices above the
collection size. An index equal to the size refers to the separate default
slot. Replacing an entry releases the previous object's listeners.
`Reset` empties the default slot and restores one empty slot per definition.
`Uninitialize` disables the archive, unsubscribes the manager outside
World Builder, clears the counter and records, then clears the indexed slots.

When the owner has game signals, the manager listens for contact and
selects the world era channel if the game contains `GameCore::Game::Eras`. Otherwise
it listens for player era changes. World Builder suppresses both manager
subscriptions. Registered quests receive war, destruction, trade route,
camp clearance, unit creation, Great Person creation, and technology and
civic acquisition events on the game signals. Bind `GameCore::Game::Signals::build`
before initialization for live district owner lookup. Religion changes and
boosts use game signals. Districts without a builder use `Manager::signals`.
Standalone fixtures use the local signals, with live Great Person delivery
when the Great People manager supplies a game. Emit `met` after contact
is visible. Each quest listens for `war` and `destroyed` followed by its
specific events, even in World Builder.
Callbacks for a shared signal run in the registration order listed in
`Kind`. Technology and civic acquisition each have separate unit-upgrade
and boost subscribers. The unit subscriber runs first. Deliver the boost
event before any acquisition it causes. `TestBoosts` connects
`ResearchEffects::dispatch` to `signals.tech_boost`. The culture trigger uses
the corresponding civic signal.

Attempts scan completed history for the directed pair, excluding only the
type with the strictly latest completion turn. A tie keeps the first record.
One active quest blocks the pair. A nonempty list always draws once, using
the low 16 bits of its length as the bound. Selection increments the counter
before passing the old ID to start. `BaseQuest::StartQuest` rechecks eligibility,
calls the registered start callback, reports and notifies before insertion.
A failed second check still appends a blank record.
Completion writes the turn, reports, notifies and calls the actor's free
envoy path. An influence rejection leaves the quest completed. Cancellation
sets state 3, invokes the cancellation callback and reports without changing
the completion turn. Only the technology boost handler restarts its scan
on successful completion.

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

## Commemoration quests

The commemoration requirement uses the context player and context game.
It checks the player's positive always-allowed count in `GameCore::Game::Eras`.
`AdjustPlayerAlwaysAllowCommemorationQuestCount` shifts the Q8 Amount by
eight bits and adds or subtracts the resulting signed count. Changing
the count alone leaves the cached requirement state unchanged. Emit
the requirement's `Begun` signal with the commemoration and player IDs.
Only a matching context player triggers reevaluation, regardless of type.
The separate availability notification expires without a game or when the
number of choices left is nonpositive. Phase eligibility follows tactical
command permission. Unregistering this notification clears its
pool of released records and leaves active notifications alone.

Bind the `CommemorationEffects` handlers to the era manager's start and
end callbacks. Supply indexed definitions with hashes, matching modifier
IDs, a configured modifier system and a shared player object factory.
Begin resolves definitions in modifier ID order before attaching any of
them. Each attachment asks for immediate activation. Both handlers use
player subtype 5 and the commemoration hash. End passes the shared owner
to `ModifierSystem::ObjectDestroyed`. The integration test changes the
definition registry during activation and checks that both effects still
apply and later unwind.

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
`GiveFreeTokenToPlayer`. The camp, unit, district and boost callbacks resolve
the actor through `Globals::EditPlayer`. The other three use `Globals::GetPlayer`.
Both paths call `EditInfluence` and pass the client as recipient. The tests use synthetic inputs. `TestRegisteredGame` exercises a bound
game component from contact and a single selection draw to an envoy award
and world cleanup. No original-engine quest comparison was run.

The allocation guard at `0x26a853a` includes the collection size and
`IndexList` at `0x26a8349` returns the default slot for that case.
The common subscriptions at `0x2c94fd7` and `0x2c9503f` precede the
specialized call at `0x2c95072`. Relocations for the unit and boost
subscribers identify both acquisition handlers per channel. The
commemoration requirement reads the context twice at `0x23b72c0` and
forwards the event through `0x24117d0`. The modifier query referenced by
`0x23e6b8b` orders rows by modifier ID. The attachment loop begins at
`0x23e6d20` and the destruction call is at `0x23e6f6a`.

Use unique stock definition hashes for selection. A missing logic slot
during selection raises a configuration error locally. The native candidate
scan dereferences each slot without a null check. Hash lookup uses a linear
scan over the collection. The local signal adapter disconnects old listeners
on repeated subscriptions for safe fixture reuse. Native repeated
initialization without teardown is unverified. The host supplies cross-manager
delivery, including the relative order of commemoration requirement and
modifier callbacks. The tests use synthetic rules and object bindings.
Synchronization, dirty tracking and archive serialization remain external.
Reports and notifications are synchronous hooks. Keep the current vector stable in
those hooks. Notification text, map markers and UI are outside scope.

The caller supplies outgoing route counts (default zero), unit and district
definitions and per-player eligibility, era references, religion and
capital state, and map improvements after destruction. Use in-bounds map
coordinates. Borrowed technology, civic and Great People managers supply
their respective queries. Missing managers disable those candidates.
Unknown tech and civic prerequisites cannot unlock an upgrade. Player IDs
must index the 64-player roster. A missing bound owner or missing actor
influence during reward is a host configuration error.
