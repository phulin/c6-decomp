# City-state quests

The player and world have different responsibilities. `GameCore::Quests::Manager`
owns the lifetime assignment count and both vectors of `GameCore::Quests::QuestData`.
The world turn archives completed records and discards cancelled records in vector order.

## Event order

Restore records afterward.

The active game exposes the same manager through its component registry.
Player lookups use its allocated roster. Player upkeep provides the
actor's influence component when available.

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
civic acquisition events on the game signals. Religion changes and
boosts use game signals. Districts without a builder use `Manager::signals`. Emit `met` after contact
is visible. Each quest listens for `war` and `destroyed` followed by its
specific events, even in World Builder. Technology and civic acquisition each have separate unit-upgrade
and boost subscribers. The unit subscriber runs first. Deliver the boost
event before any acquisition it causes. The culture trigger uses
the corresponding civic signal.

Attempts scan completed history for the directed pair, excluding only the
type with the strictly latest completion turn. A tie keeps the first record.
One active quest blocks the pair. A nonempty list always draws once, using
the low 16 bits of its length as the bound. Selection increments the counter
before passing the old ID to start. `BaseQuest::StartQuest` rechecks eligibility,
calls the registered start callback, reports and notifies before insertion.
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

## Evidence

The local Linux notes `linux-player-gpp-influence-quests-wmds-review.md`,
`linux-first-contact-consumers.md` and `linux-player38-post-stats.md` in
`/home/phulin/c6-re/docs` describe player ownership, first contact and
quest record fields.
Instruction and relocation checks include the gameplay RNG delegate
at `0x1fe5240`, the eight registration calls starting at `0x26a738a`
and the two era signal targets at `0x26a751d` and `0x26a7576`.
The eight reward implementations at `0x2c96100`, `0x2c967a0`, `0x2c96f70`,
`0x2c97a70`, `0x2c98480`, `0x2c99380`, `0x2c99ce0` and `0x2c9a520` all call
`GiveFreeTokenToPlayer`. `TestRegisteredGame` exercises a bound
game component from contact and a single selection draw to an envoy award
and world cleanup.

The allocation guard at `0x26a853a` includes the collection size and
`IndexList` at `0x26a8349` returns the default slot for that case.
The common subscriptions at `0x2c94fd7` and `0x2c9503f` precede the
specialized call at `0x2c95072`. Relocations for the unit and boost
subscribers identify both acquisition handlers per channel. The
commemoration requirement reads the context twice at `0x23b72c0` and
forwards the event through `0x24117d0`. The modifier query referenced by
`0x23e6b8b` orders rows by modifier ID. The attachment loop begins at
`0x23e6d20` and the destruction call is at `0x23e6f6a`.

A missing logic slot
during selection raises a configuration error locally. The native candidate
scan dereferences each slot without a null check. Hash lookup uses a linear
scan over the collection.

Missing managers disable those candidates.
Unknown tech and civic prerequisites cannot unlock an upgrade. Player IDs
must index the 64-player roster.
