# City command requests

The [function records](functions/city_command_requests.tsv) cover request construction,
message bodies, validation, broadcast and delivery for the six implemented
[city command handlers](city_commands.md). The `city_command_requests` namespace
keeps shared request parameters separate from the decoded `CityCommand` passed
to the live manager.

## Admission and delivery

Bind `World` to the [transfer world](city_transfer.md) and the registered handlers.
Supply the district-to-city lookup, a context for worker inputs and observers,
and a [purchase](purchase.md) binding for the selected live city. The transfer
world supplies the pause state and blocker callback. Keep these bindings and
the definition collections alive across dispatch.

The two export methods and their cache counterparts follow the same branches.
They look up the shared command manager through different accessors.

* CanStart requires an owner in 0–63. For component type 3, look up the
  district under that owner and then its city. All other component types
  go straight to the city lookup. Only a resolved city reaches request
  construction. Pass the preview flag and results through to the manager.
* Request checks the owner and the cached active-turn bit. It builds and
  broadcasts the command without resolving a city or checking live legality.
  Supply the cache query and the broadcast destination. A queued copy holds
  the target ID and shared parameters. A stream round trip creates a new
  parameter block.
* Execute repeats the live lookup and calls CanStart without preview or
  results. On acceptance, Start runs first. The message then updates the
  original owner's end-turn blockers even if the handler reported a local
  failure or requested a blocker update of its own. When the city or district
  has disappeared, or legality changed, delivery has no gameplay effects.

## Parameters

Inputs are the low 32 bits of the supplied typed values keyed by hash. The
registry resolves a command hash into a runtime ID. The base handler replaces
the shared parameters and reads optional flags and modifiers. Missing flags
retain the previous request value. The return from the parameter reader is
ignored. An unknown command hash changes the type to −1 and returns false.

| Handler | Interpretation |
| --- | --- |
| [RangeAttack](city_range_attack.md) | Reads the target coordinates. Missing coordinates request a check for available targets. |
| SetFocus | Flags also give the mode, default zero. The yield is a signed index. The low byte selects enabled. |
| ManageCitizen | Presence of the citizen key gives kind 5, otherwise the plot key gives 4, otherwise 0. |
| SwapTileOwner | Presence of the swap key sets kind 6. Absence leaves the existing kind unchanged. |
| Destroy | Flags win over the directive number or supplied hash. Neither gives zero. |
| Purchase | First present key wins in building, unit, plot, district order. A failed definition lookup stops before reading yield, formation and coordinates. |

Locations use the shared SingleLocation reader. Either missing coordinate
sets both to −9999. Purchase definitions accept an in-range collection index
first and then a type hash. Supply ordered building and district hashes and
the initialized unit collection. XP2 uses the XP1 purchase parameter reader.
The adapter retains coordinates until dispatch, when the existing queue
interface needs a plot index. Plot purchases retain their coordinate pair.

## Message body

The message type is `0x346b0a13`. The body starts with the owner and component
type as two signed 16-bit fields and a 32-bit ID. The request writes its
runtime ID, flags and any parameter block. Its local trailing byte is omitted.
The parameter version is 1. Readers consume it without a version gate.
Each block includes modifiers. Purchase writes an item index for kinds
0–2 and a formation only for kind 0. Focus uses a one-byte boolean.
The [stream helpers](../include/c6/message_stream/message_stream.hpp) use little-endian
fields and throw on short reads or failed writes.

## Evidence and limits

The pinned Linux XP2 ELF has SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
Static sources include the named request, cache, export and message methods
and the selected XP1 purchase reader. The [tests](../tests/c6/city_command_requests/city_command_requests.cpp)
distinguish the following evidence.

* The Keep City case uses the metadata from
  `c6-re/native/linux/small_fixture_city_keep.h` and
  `c6-re/artifacts/linux-city-keep/native-city-keep-1/action/city-keep.jsonl`.
  A local byte comparison matched the type and body against all 32 bytes
  of the accompanying `command.bin`. The persistent test checks its length
  and FNV-1a fingerprint `0xb53dff51`. This checks
  the message format. The [transfer tests](city_transfer.md) also deliver
  Keep and Raze and check selected archived city and RNG fields. The Raze
  command has fingerprint `0x16e7568a` at the same length.
* The Scout case uses `c6-re/evidence/linux/city-purchase-native-50818.json`.
  Unit index 20, formation 0, gold yield 2 and location (18, 11) agree with
  the recorded request. The quote is 120. Zero gold fails, 256000 Q8 succeeds,
  and 225280 Q8 remains after purchase. Occupancy then blocks a repeat.
  The probe called the manager directly. The test supplies a synthetic
  city, placement and creation callbacks and adds a message round trip.
* Citizen tests use synthetic city plots and the lock transition described
  by `c6-re/native/linux/small_fixture_citizens.h`. They check that one forced
  worker moves to index 1 and index 3 loses its worker. Turn changes,
  missing actors, stale funds, failed definition reads and blocker ordering
  are synthetic tests. The bound gameplay RNG remains unchanged.

No engine ran. The host supplies typed scalar extraction, prehashes string
directives, maintains the cached turn state and delivers broadcasts.
WMDStrike and NameCity remain unsupported. Use complete bodies
for supported IDs with a matching registry. The transport envelope, stream
recovery, other command classes and the existing handler limitations remain
outside this reconstruction.
