# Definition-indexed arrays and versioned reads

The [function records](../../../functions/serialization_array.tsv) distinguish
the generic loop checks from element codecs.

## Evidence

| Operation | DWARF declaration in Serialization_Helpers.h | New RVAs | Example |
|---|---:|---:|---|
| WriteIndexHashArray | 313 | 61 | 0x2003140 |
| ReadIndexHashArray | 335 | 66 | 0x2002e80 |
| ReadArrayVersioned | 396 | 2 | 0x20b3a70 |
| ReadIndexHashArrayVersioned | 455 | 44 | 0x1fe63a0 |

DWARF line lookup at all 173 entries gives the first executable line one
line after the corresponding declaration. GNU demangled names distinguish
the default passed by value for plain arrays from the reference used for
indexed arrays. All 173 have incoming edges in the direct call graph.
CityKnowledge::Read at 0x1ffc990 reads the yield array at 0x2002e80.
CityBuild::Read at 0x1fd3360 and the city and player Resources readers at
0x28c6270 and 0x2b6b310 call 0x1fe63a0. Its accepted version tail jumps to
the already tagged resource reader at 0x1ffc600. EspionageCityAnalysis
at 0x20af6c0 and player Culture at 0x2a6e880 use the plain versions for
Q8 values and government slots respectively.

It checks
the collection methods against DWARF and verifies the call targets and
branch patterns in the GNU listings. The normalized variants retain element
operators, widths, strides, branch labels and unwind paths. They are written
under `target/templates/serialization/array`. Review variant changes before regenerating
with `--write`. The inline assembly audit verifies these same indexes.

## Behavior and limits

Writes use an unsigned 32-bit count followed by each primary row's unsigned
hash and the value at that position. Reads resolve the hash through the
collection, decode directly into the selected element, and decode every
negative result into a temporary. Duplicate keys can overwrite the same element.
Earlier versions consume nothing and assign the fallback at each row's
collection index. Plain reads instead return the encoded count, consuming
all excess elements, or return the capacity after filling with the default.

Scalar I/O uses
the project's short-stream exceptions. Q8 field operators preserve the
signed raw word, while assigning an integer default shifts left eight bits
with 32-bit wrap.
