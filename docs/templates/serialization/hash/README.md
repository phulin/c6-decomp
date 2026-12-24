# Scalar definition hashes

The [function records](../../../functions/serialization_hash.tsv)
map 212 entries to these templates.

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
  2 and fallback -1. At or above threshold the native body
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

## Evidence

In-range
slots must contain rows, as in the native dereference.
