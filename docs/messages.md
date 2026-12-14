# Queued gameplay messages

The [function records](functions/messages.tsv) cover the pinned Linux XP2
message manager, turn messages, pause and retirement. The game accepts
externally chosen orders. The manager delivers the orders and runs the
bound gameplay code.

## Running a queue

Give each game its own `Simulation::Messages::Manager`. Assign its address to
`Initializer::messages` before setup or call `Initialize` directly.
Initialization releases old receivers and both queues, then registers
19 typed message instances in XP2 order. Each prototype is temporary.
A repeated prototype hash skips the factory. A new prototype calls its
factory and stores the result under the new object's hash. Uninitializing
releases instances in increasing unsigned hash order.

Bind receivers after initialization. Keep all referenced managers,
definitions, effects and world objects alive. The deal message requires
a reference to the game's deal context. It starts with an empty context
and needs a live one before decoding proposals.

| Binding | Action |
|---|---|
| `BindTurns` | Complete a player or game turn, unready a player, run game updates |
| `BindPlayerOperations` | Find the live player manager and process orders such as research |
| `BindSession` | Update configured player slots and emit connection and snapshot signals |
| `Simulation::CivicsCommands::Bind` | Change government and policy slots |
| `Simulation::Messages::BindDiplomacy` | Dispatch actions, sessions and statements |
| `Simulation::DealMessages::Bind` | Deliver diplomatic deals to the same diplomacy manager |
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
broadcast, encode the message with `Simulation::Messages::Encode` and the corresponding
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
`BindMessage` attaches a codec and execution callback to the registered
instance. Rebinding preserves the decoded fields, except when changing
the context of a deal. The host can use `Bind` for a custom receiver.
A known ID without a binding raises an error before decoding. The front
entry stays pending for retry. A malformed packet can also throw and
leave partially decoded fields on the instance.

## Sending and processing

`GameCore::Exports::Context` connects the manager and the turn processor. Supply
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
changes and snapshot status each send their own packet. A present array
in a numeric field converts to zero, even when the absent field has a
different default. The model accepts 32-bit integers, integer arrays,
strings and byte arrays. Character data stops at the first NUL or the
end of the supplied bytes. A send leaves execution legality open.

Five additional actions call `Context::notify` for the local player without
queuing a packet. Host migration sends an empty map. Host change requires
an explicit player ID. The mod download report carries the supplied player
and two counters for formatting. Both Play by Cloud reports supply a signed
ID and game name, in that order, defaulting to −1 and the empty string.
Status kind 1 selects Your Turn, 2 selects Game Ready and other values
still send a notice with no selected text. Player names, localization
and notification delivery belong to the host.

Use `Context::PlayerDecisionReady` for the [turn fixture's readiness
check](turn.md#work-and-decision-readiness). It combines `HasPendingMessages`
with live turn and diplomacy queries. `RequestEndTurnIfReady` applies that
check before submitting an order. Raw `RequestAction` and `QueueMessage`
retain their own XP2 behavior. At `0x2c7d420` and `0x2d5e250` the request
checks the editor flag from game configuration. Bind the same configuration
through `TurnEffects::autoplay_effects.config` to observe changes, or supply
the resolved `Context::world_builder` flag for a standalone fixture.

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

The pinned XP2 registration sequence at `0x2d23910` matches the local
inventory's constructor edges. The duplicate check and the second hash
lookup follow `0x2d23d60`. At `0x2c7d4f0` the five notice branches lead
to local reporting, including the original player check at `0x2c7d70c`.
The [message checks](../tests/GameCore/Messages/Manager.cpp) verify the typed instances,
duplicate suppression, rebinding, action parameters and local reports
with synthetic inputs.

The [turn checks](../tests/GameCore/Player/Processor.cpp) queue a pause, a rejected forced
completion, a resume and another completion. The accepted request clears
idle production overflow and hands off to the next human. Further cases
exercise game updates, game completion and restoring a player's active
turn. Retirement reaches the existing team defeat and requirement checks.
The [unit check](../tests/GameCore/Unit/Operations/Manager.cpp) delivers the Skip Turn
packet whose SHA-256 matches the supplied Core component capture. It
checks the nine resulting unit reports and selected fields. The other
delivery and recording checks are synthetic. No live engine ran.
