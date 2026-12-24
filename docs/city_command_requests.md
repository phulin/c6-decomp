# City command requests

The [function records](functions/city_command_requests.tsv) cover request construction,
message bodies, validation, broadcast and delivery for the six implemented
[city command handlers](city_commands.md).

## Admission and delivery

The two export methods and their cache counterparts follow the same branches.
They look up the shared command manager through different accessors.

* CanStart requires an owner in 0–63. All other component types
  go straight to the city lookup. Only a resolved city reaches request
  construction.
* Request checks the owner and the cached active-turn bit. It builds and
  broadcasts the command without resolving a city or checking live legality. A queued copy holds
  the target ID and shared parameters. A stream round trip creates a new
  parameter block.
* On acceptance, Start runs first. The message then updates the
  original owner's end-turn blockers even if the handler reported a local
  failure or requested a blocker update of its own. When the city or district
  has disappeared, or legality changed, delivery has no gameplay effects.

## Parameters

The registry resolves a command hash into a runtime ID. Missing flags
retain the previous request value. The return from the parameter reader is
ignored. An unknown command hash changes the type to −1 and returns false.

| Handler | Interpretation |
| --- | --- |
| [RangeAttack](city_range_attack.md) | Reads the target coordinates. Missing coordinates request a check for available targets. |
| SetFocus | Flags also give the mode, default zero. The yield is a signed index. The low byte selects enabled. |
| ManageCitizen | Presence of the citizen key gives kind 5, otherwise the plot key gives 4, otherwise 0. |
| SwapTileOwner | Presence of the swap key sets kind 6. Absence leaves the existing kind unchanged. |
| Destroy | Neither gives zero. |
| Purchase | First present key wins in building, unit, plot, district order. A failed definition lookup stops before reading yield, formation and coordinates. |

Locations use the shared SingleLocation reader. Either missing coordinate
sets both to −9999. Purchase definitions accept an in-range collection index
first and then a type hash. XP2 uses the XP1 purchase parameter reader. Plot purchases retain their coordinate pair.

## Message body

The message type is `0x346b0a13`. The body starts with the owner and component
type as two signed 16-bit fields and a 32-bit ID. The request writes its
runtime ID, flags and any parameter block.
The parameter version is 1. Readers consume it without a version gate.
Each block includes modifiers. Purchase writes an item index for kinds
0–2 and a formation only for kind 0. Focus uses a one-byte boolean.

## Evidence

The pinned Linux XP2 ELF has SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
Static sources include the named request, cache, export and message methods
and the selected XP1 purchase reader.

* The Keep City case uses the metadata from
  `c6-re/native/linux/small_fixture_city_keep.h` and
  `c6-re/artifacts/linux-city-keep/native-city-keep-1/action/city-keep.jsonl`.
  The 32-byte Keep City `command.bin` has FNV-1a fingerprint `0xb53dff51`.
  The [Raze command](city_transfer.md) has the same length and fingerprint `0x16e7568a`.
* The Scout case uses `c6-re/evidence/linux/city-purchase-native-50818.json`.
  Unit index 20, formation 0, gold yield 2 and location (18, 11) agree with
  the recorded request. The quote is 120. Zero gold fails, 256000 Q8 succeeds,
  and 225280 Q8 remains after purchase. Occupancy then blocks a repeat.
  The probe called the manager directly.
