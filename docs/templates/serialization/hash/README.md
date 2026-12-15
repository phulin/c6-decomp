# Scalar definition hashes

[Serialization/Hash.hpp](../../../../include/Serialization/Hash.hpp) implements the
five scalar templates in the XP2 namespace. The [function records](../../../functions/serialization_hash.tsv)
map 212 entries to these templates. The other 38 scalar entries in [addresses.tsv](addresses.tsv)
have existing, separately tagged simulator adapters marked with a dash.

Run `python3 -B tools/hash_assembly.py` to verify the indexes and emit normalized
GNU listings and full signatures under `target/templates/serialization/hash`.
After review, `--write` regenerates both indexes. The inline assembly audit
also checks them. Each digest covers the concrete symbols and addresses plus
the normalized instructions, including conditional branches and PLT calls.
Only the row type, corresponding getter and relocation of code addresses vary within each operation.
The audit checks row and collection member ownership against the DWARF index.

## Native evidence

DWARF lookups of the four Resource functions and the Technology versioned
reader identify these declarations in `Serialization_Helpers.h`.

| Operation | Example | Line | Shared template entries | Existing adapters |
| --- | --- | ---: | ---: | ---: |
| IndexToHash | 0x1fe7d20 | 216 | 53 | 11 |
| WriteIndexToHash | 0x1fe1fa0 | 241 | 55 | 9 |
| HashToIndex | 0x1fe81f0 | 254 | 54 | 17 |
| ReadHashToIndex | 0x1fe2010 | 293 | 28 | 0 |
| ReadHashToIndexVersioned | 0x200e180 | 440 | 22 | 1 |

* The unsigned comparison in IndexToHash selects At and GetTypeHash below
  GetCount. Otherwise Find validates the original key. The carry mask
  produces all ones on a miss and preserves the key on a hit.
* HashToIndex passes every key to Find, including small integers. A hit
  returns the stored collection index. A miss returns -1.
* The stream helpers write or read a single unsigned 32-bit field.
  CityPlotEvaluation at 0x1fd2d20 and 0x1fd2e60 processes Resource and
  Feature in that order through these helpers. The resource enum writer
  at 0x2d4ee80 also delegates to WriteIndexToHash.
* TechResearchContract at 0x200c860 passes its incoming version, threshold
  2 and fallback -1. The signed comparison skips the read below threshold
  and returns the supplied fallback. At or above threshold the native body
  reads the hash and calls HashToIndex directly.

## Production enum streams

Eight more entries in the indexes are ordinary overloads with individual RVA
markers and [function records](../../../functions/definition_streams.tsv).
DWARF places the District, Unit, Building and Project pairs at lines 444, 445,
447 and 465 of `Serialization_Helpers.cpp`. Each writer loads its four-byte
enum before resolving the repository and calling WriteIndexToHash. Each reader
reads the unsigned hash first, resolves the corresponding collection, then
stores the result of HashToIndex. Both return the original stream by reference.
The verifier checks the concrete stream signatures, enum widths and called
getters and includes the full normalized instructions in both digests.

The simulator also supplies production rules as borrowed arrays of hashes.
Its ProductionHashes view treats array positions as collection indices,
resolves duplicates in array order and skips missing slots marked with all
ones during hash lookup. These local rules share the scalar templates.
They do not bind or replace the active repository.

## Checks and limits

The [focused check](../../../../tests/Serialization/Hash.cpp) exercises all 65
row types in the new records with real DefinitionCollectionWithTypeIndex
instances. Resource rows distinguish stored indices from positions and
exercise equal hashes, small keys, high-bit hashes, missing values, exact
little-endian bytes, stream positions and signed version boundaries.

These are computed checks. No live engine comparison was run. In-range
slots must contain rows, as in the native dereference. Standard streams
and the existing message scalar codec supply the wire format and local
I/O exceptions. The checks do not establish native stream ABI, malformed
input handling in XP2, or parity of callers and existing adapters.
