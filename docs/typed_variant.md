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
to VariantKey (0x08c922b4 and 0x08c934ab). The existing simulator aliases
plot_yield::Property and plot_yield::PropertyMap now refer to the shared
value and concrete tree storage. Cleanup orders use those same values.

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
index through 0x98. Its live parameters also implement the existing reader.

The simulator preserves logical values and ownership with C++ strings,
shared child maps and the pinned EASTL containers. Layout and allocator
identity differ. Existing save and plot code still represents nested vectors
and vector maps as indexed or keyed trees. The standalone vector map preserves
insertion order. Manager registration, parent signal traversal, native
changed-handler lifetime and non-scalar SetVariant overloads remain outside
this implementation. Signal dispatch is an overridable boundary. The
configuration utility tests use a recording override. These checks use
assembly-derived expectations without running the original engine.
