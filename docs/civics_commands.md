# Government and policy commands

The [function records](functions/civics_commands.tsv) cover the Linux XP2
`CivicsCommand` message, cache requests and live queries. The
[policy manager](policies.md) applies each change.

## Delivery

The receiver reuses one message. The sender can differ from the player
in its body.

A `Cache` takes that world, a `GameCore::Cache::Player::Instance` and a broadcast callback. Requests use the cached active bit,
while execution reads the current game turn and the recipient's live
culture.

| Kind | Request | XP2 behavior at execution |
|---|---|---|
| 0 | `RequestEnactPolicy` | Resolve and validate the policy again. Mark the policy change turn even if the placement failed. |
| 1 | `RequestChangeGovernment` | Call the setter directly. A defined target can be adopted even when the eligibility query returns false. |
| 2 | `RequestClearSlot` | Attempt removal and mark the turn even for an empty slot. |
| 3 | `RequestPolicyChanges` | Mark the turn for any clear request or at least one successful placement. |

The header is `0xe57882af`. The body always includes player, command,
two signed data fields, a counted vector of signed slots and a counted
vector of unsigned policy values paired with signed slots. All fields
are 32-bit little-endian. Scalar requests resolve definition indexes before
broadcast. Batch requests copy the values as given. The underlying lookup
accepts in-range indexes and resolves hashes above `0x7ff`.
The cache admits an empty batch. Lua argument processing is separate.

Batch reports begin and end a block for `0xd559f80d`, then send the event
even if all edits failed. The policy turn write follows reporting. The
player's report sink is already bound to the owner. A transition
to government consideration instead refreshes end-turn blocking alone.

## Civic selection and unlock cost

`PROGRESS_CIVIC` and `UNLOCK_POLICIES` go through
[the player operation manager](player_operations.md).

At `0x2a78520`, a completion this turn or an open slot gives a zero price.
Escalate the maximum, minimum and per-turn reduction separately with
economic model 1. Subtract the reduction times
`current turn − 1 − policy change turn` from the maximum with 32-bit
wraparound and floor at the minimum. A zero purchase divisor throws locally.

## Evidence

The pinned module is Steam build 15296837 with SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The jump table at `0x2f847c0` selects the four branches of `0x2d21b20`.
The local `c6-re/native/linux/small_fixture_government_setup.h` fixture
constructed the packets in
`linux-small-city-government/frozen-5e6b0ca9/source/artifacts/native-small-city-government-1/action`.

| Checkpoint | Packet SHA-256 |
|---|---|
| Discipline | `19518e12358c4fc3c7720f7c21e8bda7c471acf8481fbb067c8db2c115f5c57e` |
| Urban Planning | `e4f06aa53c2b3eb352b8b7d2c6d8fb14abb1423bc3a9468337bf544427659850` |
| Autocracy | `8283b0af8223d65fe62a7d0bb6d9c7250fa6a4bc2b934114fadf4d30d3055125` |

All three recorded random streams have the same digest. The command has
no explicit RNG call. The archive exercised direct message construction. Negative slots are
rejected safely. Default message scalars use −1 where XP2 leaves them unset.

## Cache ownership

The event entry
owns the same two records after a player ID. Their destructors release the
turns vector before `Values`. Uninitializing the cache clears the civic queue
and preserves its allocation. The preceding Techs cache likewise owns its
values and turns vector. Both yield records enable step tracking with zero
initial base and modifier. The cache uses host allocations. An event update copies
all nine fields in declaration order, repeats the queue assignment and then
copies the per-civic turns. XP2 initializes only their Q8 member.

With EASTL allocator names enabled, the layout probe matched XP2 offsets
0x1d8 for Culture and 0x338 for Diplomacy within `InstanceValues`. It also
matched 0x140 bytes for Culture values and 0x160 for both the cache and
event entry. In the release build the EASTL queue is eight bytes smaller,
so each of the latter three records is eight bytes smaller. The C++ objects
are not interchangeable with raw XP2 memory.

GNU disassembly and an unoptimized compiler probe agreed on the order of
the 19 child constructors and 17 unwind calls in `InstanceValues`. A probe
without its pending abort also emitted all 18 child destructor calls.

## Government and policy capture

The supplied Linux XP2 library and
`c6-re/native/linux/small_fixture_government_setup.h` establish the
recipient, eligibility calls and packet order. The catalog rows come
from `c6-re/artifacts/linux-village-research-boost/native-3/rules/gameplay.sqlite`
opened read-only. The [command records](functions/civics_commands.tsv) and
[influence records](functions/influence.tsv) index the live cache queries,
anarchy end turn, price inputs and government definition accessors.

The archived `linux-small-city-government/frozen-5e6b0ca9/source/artifacts/native-small-city-government-1/action`
player 0 stream contains the fourth [city yield array](city_stream.md)
at byte 1180. The count is six, followed by six yield hashes paired with
signed whole changes. The archived fields in order are food, production,
gold, science, culture and faith.

| Checkpoint | Whole changes | Influence earned Q8 | Base rate Q8 |
|---|---|---:|---:|
| before | 0 0 0 0 0 0 | 768 | 256 |
| government-discipline | 0 0 0 0 0 0 | 768 | 256 |
| government-urban-planning | 0 1 0 0 0 0 | 768 | 256 |
| government-autocracy | 1 1 1 1 1 1 | 768 | 768 |

All four archived random streams have the same digest. The Autocracy
checkpoint retains both policy flags and both cards in the original slots.
The production change of one agrees with the dispatch sequence. At
`0x2a746a0` clearing retracts the cards. At `0x2a74500` and `0x2a74960`
restoration sets the active flag and fills slots without the policy
enactment dispatch at `0x2a761a4`. Government adoption at `0x2a72378`
attaches the Palace effect.
