# Diplomacy requests and delivery

The [function records](functions/diplomacy_messages.tsv) cover the three
XP2 message families, their request and delivery paths, and first meetings.
The [diplomacy manager](diplomacy.md) owns sessions and pending actions.
The [message queue](messages.md) owns the encoded bytes.

## Session initialization

At `0x29112c0` they precede nine fixed keys, statement registrations,
action registrations and the game turn listener. With no game the last step
is skipped. The default decoding tables use the same initializer with
empty database inputs. The database rows add names only.

`Manager::Uninitialize` clears names, factories, both session lists,
pending actions and the active session, then detaches the turn listener.
Shared variant declarations and pending deals survive.

The Linux `diplomacy-manager-source.json` audit in `c6-re/evidence/linux`
locates the registry lifecycle and pending list reads. At round end the scheduler invokes the forwarding
callback at `0x2914d10` on its bound session manager. It passes the turn
number through to `OnGameTurnEnded`. `GetKeyNameOrNumber` at `0x2911240` and
`GetWarTypeString` at `0x2984c20` only format names. The remaining candidate
deal item methods at `0x2c6d1b0`, `0x2c6d230`, `0x2c72520` and `0x2c72540`
write empty strings or copy action, technology and alliance identifiers
into text buffers.

## Game state

By default local requests enqueue messages.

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

The matching pass snapshots
IDs before dismissal, comparing both participants, type and subtype.
Supply `send_notice` to accept a recipient, the type
`0xe661da67` and the typed statement fields. The post-send manager call
uses `after_notice`. Multiplayer dispatch passes no session to the writer.
The existing `notify` callback observes the delivery flag.

## First meetings

For neutral first
contact a positive reply produces the reverse information exchange.
A second positive sends a StatementResult action followed by a close
command. The result reconstructs the original statement, sets the
recipient's friendly flag first and then the sender's, and reveals each
available capital to the other player in sender-first capital order.
Hospitality branches use the stored city coordinate and affect one side.
Radius one and delta zero reveal plots without granting current vision.

## Proposal requests and replies

The type table contains the 49 hashes from the XP2 statement registrations.
The 22 war hashes come from the declaration table. Registration preserves
the first factory for each key. Type validity checks membership. Creation
also requires a non-null factory. Only state and reason go into the variant map.
The third word has no identified meaning here.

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
from the reply. The queue delivers each message, including
the action emitted by a reply, in order.

For a nonhuman sender, a human's positive reply sends the embedded action
before queuing the acknowledgment. Negative and ignore queue the acknowledgment
first and also send the action. Only the initial history
entry retains an action. Between humans a refusal requests close without
sending an action. A paid action with less than the exact Q8 cost leaves both
treasuries and access unchanged, even though the sender result stays 1.

Pending statement validation delegates to the
embedded action.

## Announcements, denouncement and warnings

* An initial Defeat to an AI participant queues a fixed reply with response
  zero and the default subtype. Defeat itself leaves the player roster
  alone. Initial Greeting from the local sender also queues a zero reply
  and keeps its subtype.
  Unrecognized choices do nothing. Generic Response processing is empty.
* The player setter at `0x2aaabf0` ignores
  its boolean argument. Both values stamp the current turn, signal the
  denouncement, then apply grievances to the target against the sender. The false action skips the follow-up human announcement.
  Eligibility delegates to `valid_action` for an enabled action.
* Warning at `0x291c280` uses the first matching XP2 definition to charge
  the sender before reporting or asking for a choice. The warning
  and promise handlers synchronize the changed player's cached favor
  after each Congress call.
* A negative reply to `0xfd477c47`
  queues an initial surprise war declaration instead. Response
  `0x355c730d` sends a refusal and closes without an acknowledgment.
* SetPromise stores the action turn on the sender. Refusal refunds the
  sender with reason 9 and can apply current-turn grievances. Acceptance
  pays the other player with reason 10. Both paths record the last turn
  after the favor and grievance calls. Breach and reporting flags
  survive refresh. See [promise lifetime](diplomacy_actions.md#promise-lifetime)
  for the first-activation processing and expiry rules.

The typed overload at `0x2913e80` always returns false, even when war
report keys were appended.

## Message registration and results

A name-only declaration has no type. These declarations do
not change the field widths written by each message.

The first-meeting factory taking just two players at `0x291a2b0` uses
the greeting hash. It still writes a meeting's city field in memory.
On receipt the hash selects the greeting factory. The statement result
constructor taking fields copies the nested payload and retains −1
for absent endpoints. The base result at `0x2918620` returns immediately.
Only first meetings override it. The optional `other_result` callback
can observe the other decoded statements.

Static evidence
comes from the pinned Linux XP2 library. The first-contact research in
`c6-re/native/linux/small_fixture_first_contact.h` also documents the
pending and history ownership and the independently queued result action.
No new live or archived comparison covers these paths. No direct RNG
draw appeared in these handlers.

## Evidence

The Linux notes in `c6-re/docs/linux-first-contact-statement.md`,
`linux-first-contact-result-update.md` and
`linux-delegation-human-native-recipe.md` identify delivery order, vtable
targets and authority flags. Static inspection used the pinned XP2 library
and matching Linux Civ6 host. Host writers at `0x3961e50` and `0x3966c30`
iterate an unsigned key tree and an insertion-ordered vector respectively.
The option-zero header and member writers are at `0x3971510` and
`0x3971580`. Variant framing follows `0x395ef70` and `0x3967da0`. Unsupported
modifiers, named keys, other shapes and truncated reads throw. Boolean
padding is canonicalized. Default constructors use safe sentinels for
unused native slots.

The action factory uses the ten stock registrations. Six share a boolean
payload, including delegation. The others are friendship, promises, war
state and statement results. The statement factory covers first meetings,
greetings, generic responses, warnings, kudos, defeat and denouncement.
[Offer and demand statements](deal_messages.md) carry nested maps with
serialized deal bytes. [War declarations](war_declaration.md) use the base
statement fields. [MakePeace](war_declaration.md#peace-proposals) inherits
the ProposeAction codec. Both action slots write key `0x88916b23`.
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
queued the embedded action after the response. Subscribers can consume randomness.
