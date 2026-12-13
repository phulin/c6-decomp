# Diplomacy requests and delivery

The [function records](functions/diplomacy_messages.tsv) cover the three
XP2 message families, their request and delivery paths, and first meetings.
The [diplomacy manager](diplomacy.md) owns sessions and pending actions.
The [message queue](messages.md) owns the encoded bytes.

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
Expiry computation, creation of the notices and their subscribers remain
external.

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
Other proposal statement classes remain open.
The tests use synthetic inputs and exact expected fields derived from
the static traces. No engine execution or recorded comparison was made.
The meeting fixture checks zero gameplay and map draws. Bound turn,
visibility and reporting effects can themselves consume randomness.
