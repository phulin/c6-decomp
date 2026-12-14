# XP2 localized string values

XP2 declares `Localization::String` and imports its lifetime operations from
the pinned Linux Civ6 executable. The host is stripped. Field names in
[the value model](../include/Localization/String.hpp) are local descriptions
of the assembly, with offset names for unidentified scalar state. Host
addresses below are virtual addresses in Civ6. Only the
[XP2 records](functions/localization.tsv) count toward module coverage.

| Host addresses | Evidence |
|---|---|
| 0x3be0160, 0x3be06a0, 0x3be0740, 0x3be0800, 0x3be0860 | String initializes a vptr and two SharedStrings at +8 and +0x28. It copies or transfers the argument vector at +0x48 and form vector at +0x60. The destructor releases them in reverse order. |
| 0x3be0b20, 0x3be0b30, 0x3be0b40 | The first shared value holds the base text. The final word at +0x78 is a borrowed Language pointer. |
| 0x3bdfdf0, 0x3bdfe00, 0x3bdfef0, 0x3bdff20, 0x3be0080–0x3be00e0 | A shared char owner with array deletion, buffer length, offset and length. Move construction clears the owner and retains source lengths. |
| 0x3bebbe0, 0x3bebc00, 0x3bebd40–0x3bebe55 | Four numeric constructors share the first word. Copies share a String owner, copy a standard string and transfer two 32-bit fields. |
| 0x3beccd0, 0x3becf20, 0x3bed160–0x3bed1b4, 0x3bed2f0 | SingleFormString holds two shared strings, plurality, gender, trait and parameter vectors and two byte flags. |
| 0x3bee080, 0x3bee0c0 | StringParameter copies seven 32-bit values, three alternating pairs of shared argument and parameter owners, and a recursive vector. Exception cleanup identifies each pointer type. |

The simulator uses its own standard library. The sizes of String and
SharedString agree with native strides, but nested standard string and tuple
layouts can differ. The value model covers storage and ownership. It does
not parse, translate or compose text. It leaves the host language opaque.

XP2 DWARF marks the BuildingName and OccurenceString fields public.
Their default constructors initialize only the string, so callers must set
the scalar fields before reading or copying them. BuildingName move
assignment at 0x286b740 deliberately invokes copy assignment on the string.
Tests exercise this distinction, shared owner lifetimes, vector copies,
signed gossip type conversion and the reference returned by GetShort.

For the pending signatures, the two diplomatic result vectors use pairs of
Q8 values and localized strings. The summary repository uses the nested
standard string tuples from its XP2 DWARF field declaration and the Q8
vector copy at 0x2d3c088. DWARF entries 0x080f99c0 and 0x080f9aa0 give its
unsigned scoped enums. No summary processing or formatting was added.
