# Diplomacy requests and delivery

The [function records](functions/diplomacy_messages.tsv) cover the three
XP2 message families, their request and delivery paths, and first meetings.
The [diplomacy manager](diplomacy.md) owns sessions and pending actions.
The [message queue](messages.md) owns the encoded bytes.

## Session initialization

The [setup records](functions/diplomatic_setup.tsv) cover the registry and
turn binding. Set `Initializer::diplomacy_setup` to a `SessionSetup` with
the live session manager, registry and turn effects. Provide the type names
from DiplomacyMoodTypes, DiplomacyStatementTypes and DiplomacyStatementSubTypes
in row ID order, followed by modifier IDs whose modifier types carry the
DIPLOMACY_MODIFIER tag in query order. The caller supplies those four result
sets. At `0x29112c0` they precede nine fixed keys, statement registrations,
action registrations and the game turn listener. With no game the last step
is skipped. The default decoding tables use the same initializer with
empty database inputs. The database rows add names only. Custom runtime
factory overrides are outside the stock decoder.

`Manager::Uninitialize` clears names, factories, both session lists,
pending actions and the active session, then detaches the turn listener.
Shared variant declarations and pending deals survive. Release message
receivers before destroying their borrowed managers.

The Linux `diplomacy-manager-source.json` audit in `c6-re/evidence/linux`
locates the registry lifecycle and pending list reads. The supplied
`c6-re/docs/linux-first-contact-statement.md` identifies
the read-only name lookup and diagnostic formatting. `GetKeyName` returns a
borrowed name or null. The worklist also includes the forwarding lambda at
`0x2914d10`, a jump to the already modeled `OnGameTurnEnded`. It has no
independent gameplay body. `GetKeyNameOrNumber` at `0x2911240` and
`GetWarTypeString` at `0x2984c20` only format names. The remaining candidate
deal item methods at `0x2c6d1b0`, `0x2c6d230`, `0x2c72520` and `0x2c72540`
write empty strings or copy action, technology and alliance identifiers
into text buffers. These formatting paths and the forwarding jump are
excluded from the implementation count. No engine run was performed.

## Binding a game

After initializing the queue, call `queue.BindTurns(processor, effects)`
and `messages::BindDiplomacy(queue, game, processor, effects)`. Use the
same participant state and current local player in both managers. Supply
the ever-alive order and loaded war hashes in definition order. Keep the
owners alive while their callbacks can run. The diplomacy binding points
`effects.diplomacy` at the shared manager and installs receivers for the
three hashes. By default local requests enqueue messages. Pass false for
the last argument to retain host broadcast callbacks. Network transport,
acknowledgments and synchronization are external.

* `RequestSession(from, to, type, fields)` checks the living recipient,
  permission, both major flags, registered type and duplicate pair. It
  opens the session before constructing the statement. Optional variants
  can replace the initial response. This overload also queues AI pairs.
* `AddResponse` selects the last history entry addressed to the actor.
  It reverses endpoints and moods, preserves the initiator, and copies
  hospitality for a first meeting. Missing history creates a generic
  response. XP2 ignores the optional maps in AddResponse and AddCommand.
* Statement delivery at `0x2d22f10` uses the embedded endpoints. The
  manager checks diplomacy permission before decoding. Execute always
  drains pending statements, including after rejection.
* Action delivery at `0x2d223a0` starts with outer player IDs, then loads
  the variants. It removes the first matching type and directed pair
  before processing. It always calls GameUpdate, even for an unknown
  action. Sending with flag 2 reverses transport authority while keeping
  gameplay endpoints. Only this message family requests turn unready.
* Session delivery at `0x2d22ac0` computes human membership from the
  packed ID. A close command also runs GameUpdate when membership differs
  from two and there are no active humans, even if closing failed.
  Other session commands reach an empty handler on an open session.
  Restore takes a separate branch. It dismisses all matching notices for
  sender then recipient. A local recipient tries to restore and calls
  Process regardless of restoration success. Restore checks the sender
  for major status twice and processes immediately in the matching pair.

For notification activation supply the resolved expiry in `Notice` and
the original statement parameters in `Participant::notice_statements`,
keyed by notification ID. `ActivateNotice` marks an eligible notice expired
before enqueueing restore on the local queue. The matching pass snapshots
IDs before dismissal, comparing both participants, type and subtype.
Supply `send_notice` to accept a recipient, the type
`0xe661da67` and the typed statement fields. The post-send manager call
uses `after_notice`. Multiplayer dispatch passes no session to the writer.
The existing `notify` callback observes the delivery flag. Expiry computation,
creation of the records and their subscribers remain external.

## First meetings

Set `game.meetings` to a `MeetingEffects` with the map, initialized
visibility, per-player diplomacy and a capital plot lookup. The caller
handles reports and supplies each response explicitly. For neutral first
contact a positive reply produces the reverse information exchange.
A second positive sends a StatementResult action followed by a close
command. The result reconstructs the original statement, sets the
recipient's friendly flag first and then the sender's, and reveals each
available capital to the other player in sender-first capital order.
Hospitality branches use the stored city coordinate and affect one side.
Radius one and delta zero reveal plots without granting current vision.
Other actions and statement types use the existing processing callbacks.
There is no built-in response policy.

## Proposal requests and replies

The type table contains the 49 hashes from the XP2 statement registrations.
The 22 war hashes come from the declaration table. Registration preserves
the first factory for each key. Type validity checks membership. Creation
also requires a non-null factory. The manager overload with players sets
the endpoints after construction and optionally copies three words of
caller-supplied metadata. Only state and reason go into the variant map.
The third word has no identified meaning here.

Set `game.proposals` to a `ProposalEffects` borrowing the same
`WarContext` as [war and peace](war_declaration.md). Its deals context
supplies valid players, current turn, treasuries and the treaty manager.
Set the three whole-gold costs from the loaded economic rules. Bind
`world.contacts` for live visibility or supply `world.game.recheck_visibility`.
Supply `world.report_statement` for the local recipient's decisions.
The separate peace binding still uses its own response and result callbacks.

| Statement | Action | Effect |
|---|---|---|
| DeclareFriend | SetFriend | Writes friendship and reports from each direction, sender first. Ignore returns 12 for a human recipient. |
| Delegation | SetDelegation | Charges the sender, establishes the delegation, rechecks visibility and credits the recipient. |
| Embassy | SetEmbassy | Same payment order, with embassy and capital sight effects. |
| OpenBorders | SetOpenBorders | Payment surrounds the sender's access count change. |
| MakeAlliance | SetAllied | The native action body at `0x290e990` returns immediately. |
| RenewAlliance | RenewAlliance | Resets the duration of an existing alliance. |

For example, `game.SendAction(Delegation::CreateAction(from, to, true))`
requests a delegation. The first action to a human requests a session.
The direct statement constructor owns a new action. The generic manager
factory and the reply builder leave the primary slot empty. On delivery
each subclass reads both action slots, then rebuilds a missing primary
action in the initiator's direction. Only friendship derives its two flags
from the reply. Call `game.AddResponse(id, actor, reply)` for a choice or
`game.CloseSession(id)` for exit. The queue delivers each message, including
the action emitted by a reply, in order.

For a nonhuman sender, a human's positive reply sends the embedded action
before queuing the acknowledgment. Negative and ignore queue the acknowledgment
first and also send the action. Both paths use flags 3, preserve the gameplay
endpoints and clear the delivered reply's action. Only the initial history
entry retains an action. Between humans a refusal requests close without
sending an action. A paid action with less than the exact Q8 cost leaves both
treasuries and access unchanged, even though the sender result stays 1.

For nonhuman recipients supply `ProposalEffects::response` at every
decision, including the second query when an accepted proposal sends its
action. The optional `result` callback handles nonhuman sender effects.
The host owns evaluator and partner cache updates, event listeners,
requirements and gossip. Pending statement validation delegates to the
embedded action. Supply `valid_action` for friendship and alliance renewal,
plus `alliance_actions` in loaded reference order for renewal. The first
resolved action decides. [Diplomatic action rules](diplomacy_actions.md)
bind this callback and expose the full availability check before an order.

## Announcements, denouncement and warnings

Bind `game.proposals` for these statements and actions. Its world supplies
the current turn, bilateral relations and local statement report callback.
Supply `game.wars` too when a pledge refusal can lead to a declaration.
Without these bindings the caller handles the corresponding deliveries.

* An initial Defeat to an AI participant queues a fixed reply with response
  zero and the default subtype. Defeat itself leaves the player roster
  alone. Initial Greeting from the local sender also queues a zero reply
  and keeps its subtype. Six supplied choice hashes select friendship,
  delegation, embassy, open borders, denouncement or alliance renewal.
  Unrecognized choices do nothing. Generic Response processing is empty.
* Initial Denounce sends SetDenounced with flag 1 when the initiator is
  local, before any fixed reply. The player setter at `0x2aaabf0` ignores
  its boolean argument. Both values stamp the current turn, signal the
  denouncement, then apply grievances to the target against the sender.
  Supply `grievances_for_denouncement` and the optional `denounced`
  subscriber. The false action skips the follow-up human announcement.
  Eligibility delegates to `valid_action` for an enabled action.
* Warning at `0x291c280` uses the first matching XP2 definition to charge
  the sender before reporting or asking for a choice. Populate
  `promise_rules` in definition order and `congress` with the live player
  components. Keep player upkeep's `promise_costs` and initial `favor`
  current too. Its affordability check sums matching costs. The warning
  and promise handlers synchronize the changed player's cached favor
  after each Congress call.
* Supply `response` for an AI recipient. Only 1 accepts. The reply is
  queued before sending SetPromise with flag 1. For a human answering
  an AI initiator the original sender remains the action owner and flags
  3 assign transport to the respondent. Acceptance queues the reply
  first. Ordinary refusal increments the initiator's refusal counter,
  sends the action, then queues a negative reply. The delivered action
  increments that counter again. A negative reply to `0xfd477c47`
  queues an initial surprise war declaration instead. Response
  `0x355c730d` sends a refusal and closes without an acknowledgment.
* SetPromise stores the action turn on the sender. Refusal refunds the
  sender with reason 9 and can apply current-turn grievances. Acceptance
  pays the other player with reason 10. Both paths record the last turn
  after the favor and grievance calls. Bind `make_promise` and
  `log_promise` for external promise bookkeeping. Breach and reporting flags
  survive refresh. See [promise lifetime](diplomacy_actions.md#promise-lifetime)
  for the first-activation processing and expiry rules.

The action probe taking a decoded object returns the virtual test result.
The typed overload at `0x2913e80` always returns false, even when war
report keys were appended. The simulation keeps those keys without
localized values.

## Message registration and results

`StockMessages()` builds the statement and action factories in XP2 order
and records the ordered key registrations against one shared variant
manager. A name-only declaration has no type. These declarations do
not change the field widths written by each message. Dynamic host
variant management and database name loading are external.

The first-meeting factory taking just two players at `0x291a2b0` uses
the greeting hash. It still writes a meeting's city field in memory.
On receipt the hash selects the greeting factory. The statement result
constructor taking fields copies the nested payload and retains −1
for absent endpoints. The base result at `0x2918620` returns immediately.
Only first meetings override it. The optional `other_result` callback
can observe the other decoded statements.

The new branch and state tests use synthetic inputs. Static evidence
comes from the pinned Linux XP2 library. The first-contact research in
`c6-re/native/linux/small_fixture_first_contact.h` also documents the
pending and history ownership and the independently queued result action.
No new live or archived comparison covers these paths. No direct RNG
draw appeared in these handlers. The caller supplies all decisions.

## Evidence and limits

The Linux notes in `c6-re/docs/linux-first-contact-statement.md`,
`linux-first-contact-result-update.md` and
`linux-delegation-human-native-recipe.md` identify delivery order, vtable
targets and authority flags. Static inspection used the pinned XP2 library
and matching Linux Civ6 host. Host writers at `0x3961e50` and `0x3966c30`
iterate an unsigned key tree and an insertion-ordered vector respectively.
The option-zero header and member writers are at `0x3971510` and
`0x3971580`. Variant framing follows `0x395ef70` and `0x3967da0`.
The local codec supports boolean and signed or unsigned 32-bit fields,
statement coordinates and nested StatementResult vector maps. Unsupported
modifiers, named keys, other shapes and truncated reads throw. Boolean
padding is canonicalized. Default constructors use safe sentinels for
unused native slots. Allocation failures, arbitrary variant coercion and
malformed native behavior are outside the model.

The action factory uses the ten stock registrations. Six share a boolean
payload, including delegation. The others are friendship, promises, war
state and statement results. The statement factory covers first meetings,
greetings, generic responses, warnings, kudos, defeat and denouncement.
[Offer and demand statements](deal_messages.md) carry nested maps with
serialized deal bytes. [War declarations](war_declaration.md) use the base
statement fields. [MakePeace](war_declaration.md#peace-proposals) inherits
the ProposeAction codec. Both action slots write key `0x88916b23`. The
host replaces an existing entry, so the second slot wins on output.
Decoding looks for two keys, `0x88916b23` and `0x5540a810`. The host's
SetVariant at `0x3965590` and setters at `0x395e190` and `0x395e1d0`
give the nested action tree type 10, flags `0x05000000` and width zero.

`TestQueuedDelegation` checks the original Linux archives under
`c6-re/artifacts/linux-diplomatic-delegation` for `native-human-positive-3`,
`native-human-negative-2` and `native-human-exit-2`. It compares FNV-1a
fingerprints of the ten command, response, embedded action and close packets
and the before and after 18-byte gameplay RNG records. It also checks the
delegation flag, mandatory update count, closed session, selected history
fields and retained action ownership against `action/delegation-result.json`
and `inputs/war-delegation-runtime-after.json`. The archived host explicitly
queued the embedded action after the response. This test uses local loopback.
The supplied environment uses a cost of 25 and a sender balance of 50.
Visibility sources, recipient balance and event listeners use synthetic
inputs. No full engine execution, heap comparison or policy evaluation was
performed here. Ignore, two-human delivery, other action classes and
insufficient funds are static-trace tests. The meeting fixture checks zero
gameplay and map draws. Subscribers can consume randomness.
