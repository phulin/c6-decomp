# GameEffects factories

The four templates correspond to the XP2 DWARF classes in
`GameEffects_Factories_*.h`. [Addresses](addresses.tsv) join each RVA to one
[GNU objdump group](archetypes.tsv) and a tagged template operation. The
[function records](../../functions/game_effects_factories.tsv) include the
associated interface lifetimes, parameter constructors and two effect getters.

| Factory | Products | Method RVAs | Predicate RVAs | Size in XP2 |
|---|---:|---:|---:|---:|
| [CollectionFactory](../../../include/GameEffects/Factories/CollectionFactory.hpp) | 59 | 531 | 0 | 40 |
| [EffectFactory](../../../include/GameEffects/Factories/EffectFactory.hpp) | 771 | 6,168 | 0 | 16 |
| [RequirementFactory](../../../include/GameEffects/Factories/RequirementFactory.hpp) | 324 | 2,268 | 324 | 8 |
| [RequirementSetFactory](../../../include/GameEffects/Factories/RequirementSetFactory.hpp) | 2 | 12 | 0 | 8 |

Run the checks from a checkout with the pinned XP2 image and the primary
checkout's DWARF, GNU objdump and graph indexes. The abstract destructor
check uses clang++-18.

```sh
python3 tools/factory_assembly.py
python3 tools/xp2.py 0x25e1090 0x246f3d0 0x2456c60 0x2450340 0x2450890
cmake --build target/cpp -j2 --target check_game_effects_factories
cargo nextest run --locked game_effects_factories
```

## Assembly comparisons

[The verifier](../../../tools/factory_assembly.py) groups all 8,979 factory
methods and 324 predicates. It substitutes the concrete product, RIP-relative
addresses, PLT addresses and local branch destinations. Calls retain their
symbol names and local branches retain the destination instruction index.
The 43 groups include distinct unwind paths, register choices and padding.
The name returned by each factory points to the same literal as its product's
static getter. Constructors of collections and effects hash this name once.
Each requirement and set validation hashes the name again for a non-null
definition. Null and mismatched definitions both return UnknownError (4).
Effect validation only checks presence, returning MissingDefinition (5)
for null. All 771 effect factory removal queries return true.

A bare return in GetTypeInfo matches an empty product getter. Nonempty
getters dispatch to the concrete product. For the requirement default loop,
the definition's slot 0x28 is EditArguments. Each predicate compares the
complete argument name against GetName() with exact case. New entries append
in metadata order, leaving explicit values intact. The single F36 variant
holds the vector in a different register and shares the same algorithm.

The seven effect creation forms split into the following cases.

* F17, F22 and F23 call one of 680 concrete initializers. All normal exits
  set AL to one and no branch enters after that assignment.
* F20 elides 16 initializers. Vtable slot zero for each product resolves to
  a two-instruction true return.
* F21 checks 17 concrete initializers, F24 checks 56 calls to the inherited
  DiplomacyBaseEffect initializer and F25 checks two virtual calls.

Both sets use the always-successful SimpleRequirementSet initializer. The
324 requirements test the result from SimpleRequirement or ConstRequirement.
The [shared allocation helper](../../../include/GameEffects/Factories/Factory.hpp)
uses the GameEffects allocator and checks success. Collection creation first
checks the owner's instance id, then reads it again after initialization.
An expired matching weak reference does not end the search. Registration
reuses the first expired slot, regardless of its former owner.

## Coverage and limits

The [focused check](../../../tests/GameEffects/Factories/factories.cpp)
registers the actual GrantStrengthPerAdjacentUnitType factory and checks its
metadata. Its gameplay initialization remains pending. Instrumented products
exercise the shared factory implementations, including failure, exception
cleanup, type validation, argument extension and cache lifetime. The tests
do not construct every XP2 product. Some existing simulator classes still
use their own parameter types or bases. Only the virtual methods needed
here are restored on the product, owner and definition interfaces. The
standalone C++ library provides its own container and shared ownership
layouts. These checks establish no binary compatibility with XP2.

The ten abstract deleting destructors consist of `ud2`. The verifier matches
each two-byte D0 symbol against Clang 18 output for the reconstructed
abstract base at -O2. Derived destruction exercises the ordinary base
destructor. The unreachable D0 entry is checked by disassembly only.

## Product metadata

The [product records](../../functions/effect_metadata.tsv) cover 890 static
name getters and 1,154 static metadata builders. Of the builders, 1,052
return immediately. The other 102 use the existing TypeInfo and argument
setters. The 151 Argument calls include a repeated ForeignCities lookup in
AdjustGovernorIdentityPressure. The second description replaces the first.
Names and descriptions retain XP2 spelling, including truncated literals.

Run the [offline comparison](../../../tools/effect_metadata.py) after building
the C++ library. It reads the configured EASTL flags and library from
`C6_BUILD`, which defaults to `target/cpp`.

```sh
python3 tools/effect_metadata.py
```

The comparison checks DWARF declarations and ELF symbols, reads name and
argument literals from the pinned image and follows the complete GNU
objdump listings for these straight-line methods. It derives interface
GUIDs from the native getters. It directly calls every recorded C++ method,
checking each builder on fresh and prefilled state. This is offline evidence.
The check does not run the engine or instantiate product lifetimes.
