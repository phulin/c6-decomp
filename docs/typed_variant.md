# Typed variant evidence

The Linux XP2 configuration utility CU has a 32-bit unsigned VariantKey
(DIE 0x06cf8fd3), a signed short VariantValueType (0x06cf87bf) and a
24-byte TypedVariant (0x06cf9008) containing VariantType at zero and
ArrayVariant at eight. KeyedTypedVariant places the key at zero and
the value at eight (members 0x072ed291 and 0x072ed29d).

PropertyMap names the **keyed interface** in Route_Instance.h (0x093204cb),
Plot_Instance.h (0x05b837f9), GameCore_IPlot.h (0x0a2a675c), GameCore_IMapFeature.h
(0x0a132b3a), GameCore_IMapImprovement.h (0x0a141207), Player_Manager.h
(0x08c92d3a) and Lua_DynamicPropertiesHelpers.h (0x0a528285).
Player_Instance.h also aliases PropertyValue to TypedVariant and PropertyKey
to VariantKey (0x08c922b4 and 0x08c934ab). Cleanup orders use those same values.

XP2 only declares the two map classes in the configuration CU. The matching
Linux Civ6 executable provides their bodies. The direct base RTTI pointers
at 0x53b38b0 and 0x53b3c10 both point to TypedVariantKeyedContainer
(0x53b40e0). Its constructor at 0x3961fd0 calls VariantContainer's.
XP2 0x27754c0 and 0x291b290 dispatch size at offset 0x28 to the EASTL
unsigned-key tree and vector of KeyedTypedVariant respectively. The vector
inserts with push_back at host 0x3965070. The map vtable address point
0x53b3690 gives const and mutable FindVariant at slots 0x60 and 0x68,
GetVariant at 0x70 and bool, int, uint and float SetVariant at 0x88 through
0xa0. The setters invoke SignalKeyValueChanged at slot 0x38 after insertion
or change. XP2 SetDefaultValue directly replaces an existing forced value
without using this signal. BuildImprovement writes the resolved unsigned
index through 0x98.

## Definition properties

XP2 0x2641270 reads Name and Value in the order supplied by the collection
query. The first non-null pair creates a typed vector map. The two exact lowercase Boolean spellings precede numeric recognition
at 0x2641480. A single leading sign and at most one decimal point are legal.
No digit is required, so empty text loads as integer zero and "." as float
zero. Integer conversion retains the low 32 bits of Linux strtol.

The Linux Civ6 host supplies query calls through its vtable at 0x53b3440,
including Bind at 0x58, Reset at 0x38 and GetText at 0xe8.
The default manager registers a name once per key at host 0x396a2b0.
CreateKey at 0x396a350 calls through 0x54044c8 to 0x3968580, which uses
CRC polynomial 0xedb88320 and seed 0xffffffff without a final complement.
Vector map string writes at host 0x3965950 include a terminating byte.

Run `python3 tools/definition_properties.py` to check all 324 DWARF row
methods against their GNU listings and verify the three pinned literals.
172 forward their own GetTypeName result to IProperties. The other 152
contain only a return instruction. Ordinary rows inherit IProperties and own their maps.

## Lua dynamic properties

[The XP2 property methods](functions/lua_properties.tsv) use the live
owner maps. Unallocated player
references return no results where the native caller would dereference a
null player. Wrong scoped receiver types use the existing Lua error path.

XP2 0x2c9b170 probes key zero for a nonnumeric, nonstring argument. An
empty string returns no results. At 0x2c9b200 the setter rejects 0 and
0xffffffff, reports the valid key before conversion and removes on either
nil or a missing argument. Its status enum comes from line 23 of
Lua_DynamicPropertiesHelpers.h. Map slot 0x150 calls Civ6 0x3960e90,
which preserves an existing entry and inserts an empty one on a miss.
Civ6 0x2f85e08 truncates numeric keys to a signed 32-bit integer.

The Linux host adapters at 0x36b25a0, 0x36b2600 and 0x36b26e0 lead to
0x3bf3870, 0x3bf3df0 and 0x3bf41c0. Lua writes use Boolean, int32, float,
terminated char8 and recursively owned map values. Numeric strings are
coerced at the outer level. Table keys and values use their exact Lua tags
at 0x3bf4380. A top-level unsupported value leaves the created or previous
entry intact. Numeric and Boolean arrays use one-based indexing.
A single int32 coordinate becomes a table with x and y fields.
Vector conversion uses reserved key `0x22ce766e`. Numeric parsing uses
Lua 5.1.
