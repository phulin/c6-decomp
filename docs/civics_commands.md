# Government and policy commands

The [function records](functions/civics_commands.tsv) cover the Linux XP2
`CivicsCommand` message, cache requests and live queries. The
[policy manager](policies.md) applies each change. All choices come from
the caller.

## Delivery

Create a `Simulation::CivicsCommands::World` with the game's processor and turn effects.
For each recipient, bind a `Player` to the policy context and current policies.
Keep the player, rules, world and managers alive. Call
`Simulation::CivicsCommands::Bind(manager, world)` after message initialization.
The receiver reuses one message. The sender can differ from the player
in its body.

A `Cache` takes that world, a `GameCore::Cache::Player::Instance` and a broadcast callback. The
callback in [the tests](../tests/GameCore/Messages/CivicsCommand.cpp) encodes the packet
and queues it for local delivery. Requests use the cached active bit,
while execution reads the current game turn and the recipient's live
culture. The host supplies the current era, age and modifiers. An
unbound in-range player is a local integration error.

| Kind | Request | XP2 behavior at execution |
|---|---|---|
| 0 | `RequestEnactPolicy` | Resolve and validate the policy again. Mark the policy change turn even if the placement failed. |
| 1 | `RequestChangeGovernment` | Call the setter directly. A defined target can be adopted even when the eligibility query returns false. |
| 2 | `RequestClearSlot` | Attempt removal and mark the turn even for an empty slot. |
| 3 | `RequestPolicyChanges` | Clear all supplied slots in order, then attempt all placements. Mark the turn for any clear request or at least one successful placement. |

The header is `0xe57882af`. The body always includes player, command,
two signed data fields, a counted vector of signed slots and a counted
vector of unsigned policy values paired with signed slots. All fields
are 32-bit little-endian. Scalar requests resolve definition indexes before
broadcast. Batch requests copy the values as given. The underlying lookup
accepts in-range indexes and resolves hashes above `0x7ff`. The caller
supplies the type hashes on the policy and government definitions.
The cache admits an empty batch. Lua argument processing is separate.

Batch reports begin and end a block for `0xd559f80d`, then send the event
even if all edits failed. The policy turn write follows reporting. The
player's report sink is already bound to the owner. Player-only events use
−1 for the optional object ID. Every command to a human in slots 0–63,
including an unknown kind, calls `Processor::UpdatePlayer`. A transition
to government consideration instead refreshes end-turn blocking alone.

## Civic selection and unlock cost

`PROGRESS_CIVIC` and `UNLOCK_POLICIES` go through
[the player operation manager](player_operations.md). Use the same player
culture for both paths. The operation caller supplies the calculated price
to `Simulation::PlayerOperations::Unlock` at execution. The `culture_queries` test
chooses Code of Laws, completes it, fills two slots through a queued batch,
then pays for another change through that operation.

At `0x2a78520`, a completion this turn or an open slot gives a zero price.
Otherwise, take the larger completed percentage of techs and civics.
Escalate the maximum, minimum and per-turn reduction separately with
economic model 1. Subtract the reduction times
`current turn − 1 − policy change turn` from the maximum with 32-bit
wraparound and floor at the minimum. A missing speed supplies 100 instead.
Apply the optional positive faith conversion divisor, then subtract the
signed purchase remainder. A zero purchase divisor throws locally.
Standard speed and parameter defaults come from the read-only
`linux-village-research-boost/native-3/rules/gameplay.sqlite` catalog.

## Evidence and limits

The pinned module is Steam build 15296837 with SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The jump table at `0x2f847c0` selects the four branches of `0x2d21b20`.
The local `c6-re/native/linux/small_fixture_government_setup.h` fixture
constructed the packets in
`linux-small-city-government/frozen-5e6b0ca9/source/artifacts/native-small-city-government-1/action`.
The test reconstructs the three 28-byte packets from the choices and
compares all fields against the corresponding `nativecommand.bin` words.
It checks the slot order at each checkpoint from player stream offset
33550 and the selected final government state described in the
[policy evidence](policies.md). A separate local check compared the encoded
packets byte for byte with those three files, replayed the original packets
through the receiver and checked all eight slot records against the archived
player streams. No capture is required by the C++ test.

| Checkpoint | Packet SHA-256 |
|---|---|
| Discipline | `19518e12358c4fc3c7720f7c21e8bda7c471acf8481fbb067c8db2c115f5c57e` |
| Urban Planning | `e4f06aa53c2b3eb352b8b7d2c6d8fb14abb1423bc3a9468337bf544427659850` |
| Autocracy | `8283b0af8223d65fe62a7d0bb6d9c7250fa6a4bc2b934114fadf4d30d3055125` |

All three recorded random streams have the same digest. The command has
no explicit RNG call. Supplied subscribers and the turn processor may have
additional effects. The archive exercised direct message construction.
Cache admission, batch ordering, reports, unlock prices and blocker updates
have instruction-derived unit tests. No live engine ran. Network delivery,
broadcast side effects and subscribers remain external. Negative slots are
rejected safely. Default message scalars use −1 where XP2 leaves them unset.

## Cache ownership

The command adapter borrows a world and broadcasts messages. The separate
`GameCore::Cache::Player::Culture` member of `InstanceValues` borrows the
cached player, owns `Values` and keeps the turns vector last. The event entry
owns the same two records after a player ID. Their destructors release the
turns vector before `Values`. Uninitializing the cache clears the civic queue
and preserves its allocation. The preceding Techs cache likewise owns its
values and turns vector. Both yield records enable step tracking with zero
initial base and modifier. The cache uses host allocations. An event update copies
all nine fields in declaration order, repeats the queue assignment and then
copies the per-civic turns. The caller must populate the reflection scalars
before copying an event. XP2 initializes only their Q8 member. Filling
from live culture and sync checking remain pending.

With EASTL allocator names enabled, the layout probe matched XP2 offsets
0x1d8 for Culture and 0x338 for Diplomacy within `InstanceValues`. It also
matched 0x140 bytes for Culture values and 0x160 for both the cache and
event entry. In the release build the EASTL queue is eight bytes smaller,
so each of the latter three records is eight bytes smaller. The C++ objects
are not interchangeable with raw XP2 memory.

GNU disassembly and an unoptimized compiler probe agreed on the order of
the 19 child constructors and 17 unwind calls in `InstanceValues`. A probe
without its pending abort also emitted all 18 child destructor calls.
The complete aggregate is still pending because several children cannot
yet be constructed. The focused checks exercise Techs, Culture, the event
entry and the registered gameplay component on synthetic inputs.
