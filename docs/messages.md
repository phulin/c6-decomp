# Queued gameplay messages

The [function records](functions/messages.tsv) cover the pinned Linux XP2
message manager, turn messages, pause and retirement. The manager delivers the orders and runs the
bound gameplay code.

## Running a queue

Initialization releases old receivers and both queues, then registers
19 typed message instances in XP2 order. Each prototype is temporary.
A repeated prototype hash skips the factory. A new prototype calls its
factory and stores the result under the new object's hash. Uninitializing
releases instances in increasing unsigned hash order.

The session shares the processor's slot configuration. A connection runs a game
update outside a new turn. Swaps update even at a turn boundary.

A sender ID
is separate from the player ID in the packet. Do not feed it untrusted replay files.

`QueueMessage` owns a copy of each nonempty packet. `ProcessMessages`
drains in arrival order, including packets queued by earlier commands.
`ReceiveMessage` peeks at the type, rewinds the stream, decodes the
packet, then sets the execution flag around the gameplay call. The manager removes
it before sending signal `0x9ea4c222`. Unknown IDs skip decoding. A malformed packet can also throw and
leave partially decoded fields on the instance.

## Sending and processing

`GameCore::Exports::Context` connects the manager and the turn processor. The selected transport receives
an approved unready message before an action that unreadies the sender.
The action is sent even when unready approval fails. Its receiver checks
legality again. The send callbacks can copy a packet into the manager
through `QueueMessage` for later `ProcessMessages` delivery.

`Context::RequestAction` accepts an XP2 action hash, a player ID and an
optional parameter map. World
Builder suppresses all actions. End Turn defaults to subtype `NONE`
and accepts a raw number or a name. Explicit unready requires approval
before broadcast. Retirement, pause, updates, player swaps, connection
changes and snapshot status each send their own packet. A present array
in a numeric field converts to zero, even when the absent field has a
different default. A send leaves execution legality open.

Host migration sends an empty map. Host change requires
an explicit player ID.
Status kind 1 selects Your Turn, 2 selects Game Ready and other values
still send a notice with no selected text.

Raw `RequestAction` and `QueueMessage`
retain their own XP2 behavior. At `0x2c7d420` and `0x2d5e250` the request
checks the editor flag from game configuration.

`Context::Update(false)` invokes only the autoplay update. It does not
advance gameplay.

## Recording and playback

Recording keeps the sender, a second 32-bit word, and a length-prefixed
copy of the packet. The pinned queue writer leaves the second word
untouched when enqueuing a new packet. `WriteRecordQueue` writes version
one and a count. Incremental recording uses an all-ones count followed
by entries through the end of the stream. A successful save clears
recorded entries and restarts the incremental header.

`ReadRecordQueue` appends complete entries from either format.
`SetPlayback(true)` transfers the recorded entries to the end of the
pending queue on the transition to playback. It does not process them.
`HasPlayback` reports a loaded recording that remains eligible.

## Evidence

The pinned XP2 registration sequence at `0x2d23910` matches the local
inventory's constructor edges. The duplicate check and the second hash
lookup follow `0x2d23d60`. At `0x2c7d4f0` the five notice branches lead
to local reporting, including the original player check at `0x2c7d70c`.
