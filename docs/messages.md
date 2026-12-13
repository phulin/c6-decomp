# Queued gameplay messages

The [function records](functions/messages.tsv) cover the pinned Linux XP2
message manager, turn messages, pause and retirement. The game accepts
externally chosen orders. The manager delivers the orders and runs the
bound gameplay code.

## Running a queue

Give each game its own `messages::Manager`. Assign its address to
`Initializer::messages` before setup or call `Initialize` directly.
Initialization releases old receivers and both queues, then registers
19 type IDs. Bind receivers after initialization. Keep all referenced
managers, definitions, effects and world objects alive.

| Binding | Action |
|---|---|
| `BindTurns` | Complete a player or game turn, unready a player, run game updates |
| `BindPlayerOperations` | Find the live player manager and process orders such as research |
| `BindSession` | Update configured player slots and emit connection and snapshot signals |
| `civics_commands::Bind` | Change government and policy slots |
| `messages::BindDiplomacy` | Dispatch actions, sessions and statements |
| `deal_messages::Bind` | Deliver diplomatic deals to the same diplomacy manager |
| `BindPause` | Toggle a shared pause state and notify subscribers |
| `BindRetirement` | Resolve retirement through the victory manager |
| `BindUnitOperations` | Decode [unit orders](unit_operations.md) and update the unit's queue |
| `BindUnitCommands` | Revalidate and execute [unit commands](unit_commands.md) |
| `BindCityOperations` | Send [production orders](city_operation_requests.md) to the bound owner's queues |
| `BindCityCommands` | Resolve and execute [city commands](city_command_requests.md) |

The session shares the processor's slot configuration. The host supplies
notification, event and signal subscribers. A connection runs a game
update outside a new turn. Swaps update even at a turn boundary.
Decision-making remains external. Localized strings are omitted.

Use the same pause state for the `BindTurns` pause query. For a cache
broadcast, encode the message with `messages::Encode` and the corresponding
codec, then call `QueueMessage(sender, bytes)`. The default codec works for
turn messages, retirement, pause and outgoing city commands. A sender ID
is separate from the player ID in the packet. Network admission and
permission to submit an order are external. This layer accepts trusted
in-memory packets. Do not feed it untrusted replay files.

`QueueMessage` owns a copy of each nonempty packet. `ProcessMessages`
drains in arrival order, including packets queued by earlier commands.
`ReceiveMessage` peeks at the type, rewinds the stream, decodes the
packet, then sets the execution flag around the gameplay call. The
front entry stays pending throughout execution. The manager removes
it before sending signal `0x9ea4c222`. Unknown IDs skip decoding.
Each bound type reuses a message instance. The host can supply other
receivers with `Bind`. A known ID with no binding raises an error.
Malformed packets can throw and leave the front entry pending.

## Sending and processing

`messages::Context` connects the manager and the turn processor. Supply
the broadcast and local send callbacks. The selected transport receives
an approved unready message before an action that unreadies the sender.
The action is sent even when unready approval fails. Its receiver checks
legality again. The send callbacks can copy a packet into the manager
through `QueueMessage` for later `ProcessMessages` delivery.

`Context::RequestAction` accepts an XP2 action hash, a player ID and an
optional parameter map. Use player -1 to resolve the local player. World
Builder suppresses all actions. End Turn defaults to subtype `NONE`
and accepts a raw number or a name. Explicit unready requires approval
before broadcast. Retirement, pause, updates, player swaps, connection
changes and snapshot status each send their own packet. Other scalar
parameters use 32-bit values. Notification-only actions are omitted.
A send does not imply that execution will accept the action.

Use `HasPendingMessages` when testing player decision readiness.
`Context::Update(false)` invokes only the autoplay update. It does not
advance gameplay. The six-round [turn fixture](turn.md) submits End Turn
through `RequestAction` for humans and queues externally supplied NPC
completions, obtains pending status from the manager
and matches 54 archived handoff observations with external decisions.

## Recording and playback

Recording keeps the sender, a second 32-bit word, and a length-prefixed
copy of the packet. The pinned queue writer leaves the second word
untouched when enqueuing a new packet. Local entries use zero and loaded
entries preserve the supplied value. `WriteRecordQueue` writes version
one and a count. Incremental recording uses an all-ones count followed
by entries through the end of the stream. A successful save clears
recorded entries and restarts the incremental header. The chunk callback
borrows the byte view for the duration of the call.

`ReadRecordQueue` appends complete entries from either format.
`SetPlayback(true)` transfers the recorded entries to the end of the
pending queue on the transition to playback. It does not process them.
`HasPlayback` reports a loaded recording that remains eligible. New
live input revokes that eligibility. Archive I/O, save notifications
and recording events require host bindings.

## Evidence

The [turn checks](../tests/turn.cpp) queue a pause, a rejected forced
completion, a resume and another completion. The accepted request clears
idle production overflow and hands off to the next human. Further cases
exercise game updates, game completion and restoring a player's active
turn. Retirement reaches the existing team defeat and requirement checks.
The [unit check](../tests/unit_operations.cpp) delivers the Skip Turn
packet whose SHA-256 matches the supplied Core component capture. It
checks the nine resulting unit reports and selected fields. The other
delivery and recording checks are synthetic. No live engine ran.
