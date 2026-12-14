# Player operation requests

The [function records](functions/player_operation_requests.tsv) connect the
Linux XP2 exports, request streams and message to the [player operation
handlers](player_operations.md). The [tests](../tests/c6/player_operations/player_operation_requests.cpp)
use synthetic state and byte strings. No game or network session ran.

## Validation, submission and execution

Bind a gameplay manager to the acting player. `CanStartPlayerOperation` at
`0x2c7e3b0` forwards the operation, parameters, visibility flag and optional
results directly to that manager. It does not read the turn cache.

For submission, populate `Cache::players` by player ID with the same cached
turns used for [city orders](city_operation_requests.md). Supply a synchronous
broadcast callback that encodes or copies the temporary message. The context
at `0x2c7e2f0` rejects IDs outside 0–63. It queries the cached active flag
even for Start Observer Mode, the sole hash allowed when inactive. This
path has no unready check. A missing cache slot is treated as unavailable
here. The original assumes initialized cache pointers.

The call at `0x2c7e343` proceeds to message construction and broadcast
without testing the result of `MakeRequest`. Failed conversion of a known
operation can leave the type set with empty parameters. An unknown hash
leaves a fresh request's sentinel type and append mode. These messages can
still cause reports, so callers seeking a legal choice should query
`CanStartPlayerOperation` first.

The default constructor sets message type `0xc45de12f`. The name pointer
at `0x3c00600` references `PlayerOperation` at `0x2f850dd`. The local default
owner is −1 until initialization or decoding. The native default constructor
does not initialize that field. Construction with an owner copies the
request and its ordered parameter values. The message unreadies the turn.
At execution, supply the manager for the decoded owner. A mismatched binding
does nothing. The tail call at `0x2d26d70` delegates to `Manager::Process`,
which handles the live turn gate, registered handlers, reports and blocking.

## Body and request stream

The body begins with a 32-bit player ID. Request serialization at
`0x2d26c10` writes a 32-bit operation hash and a 32-bit insertion mode
before calling the host typed vector map serializer with option 1.
The inverse at `0x2d26c50` supplies a null replacement manager. Neither
reader validates enum values.

The host adapter follows the static Linux findings in
`c6-re/docs/linux-unit-wire-variants.md` and
`c6-re/evidence/linux/unit-wire-contracts-variants.json`. In the pinned
Linux host, the default vector map at `0x3964b20` binds the default manager.
A nonempty map writes `0x80000001`, a count, then keys in insertion order.
Each numeric key has a 16-bit byte length and optional name. The reader
also accepts unnamed input. A zero count alone encodes an empty map.
Name lookup and registration in the global host dictionary are external.
Supply names on parameter entries if available. A name never replaces
the saved numeric key.

The adapter covers the existing gameplay parameter subset. Integer scalars
and arrays preserve their signed or unsigned 32-bit tags and raw bits.
New entries default to unsigned. The host setters at `0x3965830`,
`0x3965860`, `0x3965890` and `0x3965950` route byte arrays, integer arrays
and strings through the creation path at `0x395e390`. They use zero type
modifiers. Nonempty strings include the terminator. A char8 buffer ending
with a single terminal NUL decodes as text. Other byte buffers stay opaque.
The zero-length branch at `0x39663d0` copies an array with only flag
`0x20000000` and an inline zero. The host reader clears those bits. An
empty integer array therefore yields scalar zero after transport, unlike
an array passed directly to a handler. The adapter discards leftover
element width after this normalization.

Nested containers, other value types, modifiers and unsupported storage
forms raise exceptions. The local reader and writer limit the map to
4,096 entries and require array counts to fit the 24-bit field. The tests
check exact synthetic byte order, rejection of malformed input, independent
ownership, a registered handler and research queue changes. No captured
player order or live comparison is claimed.
