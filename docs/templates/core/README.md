# XP2 template methods

Run `python3 -B tools/template_assembly.py` in a checkout with the pinned class and graph caches.
The class cache was checked against XP2 image bytes by `class_assembly.py`. The script checks
the image ID and listing digest before using a listing. It resolves class members from
`methods.tsv` and ELF symbols, parsing nested type arguments and function signatures.
A mention of a type in a parameter does not make it the owner. Nested SignalLink and
WeightedElement methods belong to their enclosing templates.

The initial 18 families cover 7,346 RVAs in 749 concrete outer types. There were 575
existing implementations and 6,771 pending addresses. The eight external library
families are outside this set. The forwarding Signal constructor adds 189 addresses,
bringing the total to 7,535 across 19 families. Optional, ParentPtr, StaticRegistry and
AutoRegister add 197 addresses, for 7,732 across 23 families. Q8 raw field access and integer
assignment bring the total to 7,735. The 246 indexed definition comparators bring it to 7,981.
The three Q8 constructors bring the total to 7,984. Signed comparison, compound
addition and compound multiplication bring it to 7,987. The governor list
constructor and destructor bring the total to 7,989. Ten feature layout pool
methods bring the total to 7,999. Q8 compound subtraction brings it to 8,000.
The six Q8 methods used in displaced sight bring the total to 8,006.
The remaining 17 Q8 entry points bring it to 8,023. The map component base,
map container and shared live entries add 11 addresses. Unit attribute save
and load add two more, bringing the total to 8,036. The map registry name lookups
and unit cell resize bring it to 8,039. The formation pool constructor, destructor,
Add, Remove and AddBlock bring it to 8,044. The game CoreComponent constructor,
base destructor and three abstract deleting destructors bring the total to 8,049.

* `addresses.tsv` maps each RVA to one named operation. A dash selects an existing
  separately tagged adapter. Otherwise the definition has a matching Linux XP2 template
  marker. Implicit special members point to the class declaration. `stitch_audit.py`
  enforces unique coverage and resolves lambda parents.
* `archetypes.tsv` records counts, a real member RVA, and a digest of every normalized
  signature, instruction, owner and address under that operation. Re-run with
  `--write` only after reviewing changes. `inline_assembly.py` checks these digests even
  when refreshing pending blocks.
* `target/templates/assembly.txt` gives a parameterized example for each of the 270
  named operations. `instances.tsv` resolves each RVA to its exact variant.
  `variants.tsv` and `variants.txt` retain all 542 strict variants and their overloads.
  Use `python3 -B tools/xp2.py 0x...` for original instruction addresses.
  Local labels replace PCs. $Self, $T0, $N and $Args denote the class, argument zero,
  inline capacity and dispatch pack. Indirect calls, cleanup, offsets, immediates,
  branch directions and non-vtable data references remain visible.

## GameCore fixed point

In the pinned Linux image, DWARF typedef DIE `0x312fc` under `GameCore`
(`GameCore_FixedPoint.h` line 17) resolves `FixedPoint` to the global
`FixedPointT<8>` at `0xa5964`. Its four bytes hold `m_rawValue` at offset zero
(`RawValueType` is `int`). GNU symbols confirm the by-value parameter of
`GameCore::AI::DealItemEval::DealItemEval(int, FixedPointT<8u>)` at `0x206f570`
and the output reference of
`GameEffects::Effects::AdjustExtraUnitCopy::GetMetaDataValue` at `0x234bb00`.
The latter returns false without writing the output. The production modifier
check verifies type identity, size and preservation of a signed Q8 value.
Constructor DIEs `0xa59ab`, `0xa59cc` and `0xa59df` declare the default,
integer and float overloads. The default constructor at `0x1fceb60` stores zero.
The integer constructor at `0x1fcc8b0` jumps to assignment at `0x1fcdc10`,
which shifts the word left eight bits and discards overflow. The float
constructor at `0x1fceb50` jumps to assignment at `0x1fceb70`, which floors
the whole part and truncates the scaled fractional part. For example,
`FixedPoint{1}` stores 256. For an already scaled word, use `SetRaw` or
the simulator's local `FromRaw` adapter. Signed comparison at `0x1fe4bb0` uses
the raw words. Addition at `0x1fe5330` wraps in 32 bits. Multiplication at
`0x1fe2590` sign-extends both inputs, multiplies at 64 bits, shifts right eight
and stores the low word. The tree analysis checks cover Q8 negative products
and overflow in both compound operations.
Displaced sight uses signed greater-than at `0x1fe2b30`, wrapping addition at
`0x1fceae0` and both subtraction overloads at `0x1fe4aa0` and `0x1fe5580`.
Division at `0x1fe55e0` sign-extends and shifts the numerator left eight bits
before signed division. It keeps the low word of the quotient. Absolute value
at `0x2003760` multiplies negative inputs by Q8 minus one, preserving INT32_MIN.
The copy constructor delegates to a single word assignment. Defaulted C++
copies preserve the stored value. Both `IsPositive` overloads include zero.
`Floor` uses an arithmetic shift and `Ceil` increments that quotient if the
fraction byte is nonzero. `AsFloat` adds the unsigned fraction to the signed
whole part using single precision.

The three percentage routines declared at lines 137, 156 and 214 of
`Math_FixedPointT.h` use signed 64-bit products and division toward zero.
Forward scaling divides by 25,600. Inverted scaling multiplies by 25,600
and divides by the supplied raw word, returning a copy on zero. Overflow
sets an optional flag and successful operations leave it untouched.

An isolated comparison executed the pinned routines with their local PLT
references resolved and host `floorf`. For the 17 added entries, 400 boundary
pairs and 100,000 seeded pairs matched on raw results, comparisons, conversions,
assignment destinations and optional flags as applicable. Division assignment
excluded zero divisors. The income stream routine at `0x21c4bf0` matched the
C++ calculation on 2,400 triples. These checks used no game state or RNG.
Enclosing layouts and C++ ABI compatibility remain unchecked.

## GameCore message signals

DWARF in `Signals.h` lines 72–218 places the 24-byte
`GameCore::Message::SignalBase::ProtoSignal` over private `CollectorInvocation` and
public `ISignal` bases. The callback ring pointer and unsigned count are at offsets
8 and 16. Its nested 80-byte XP2 `SignalLink` stores Next, Prev, Function and signed
RefCount at offsets 0, 8, 16 and 64. The simulator uses its host std::function layout.
The map signature is `void(GameCore::Map::Instance*)` with `CollectorDefault<void>`.
Its three direct RVA markers and the 2,252 template-only records cover 2,255 distinct
addresses. The forwarding Signal constructors have their own 189 addresses.

For the map, 0x268e970 installs an optional initial callback outside the count.
0x268ea20 creates a circular sentinel with two references. Subscribe at 0x2667740
increments the count before inserting at the tail (0x2695e80). Unsubscribe at
0x268e9d0 clears the handle before decrementing the count, clearing the function
and releasing the link. It trusts the receiver. Dispatch at 0x2a492b0 takes a
reference to the next link after each invocation and before dropping the current
reference. Destruction at 0x266c0e0 unlinks remaining callbacks in forward order
and drops both sentinel references.

The C++ implementation keeps a disconnected active target alive through its final
invocation so self-removal can safely access captures. Nested calls skip it immediately.
It releases traversal references on exceptions and frees detached nodes at teardown.
The signal must outlive active dispatch and all handles that still point to it.
Destroying the source in a callback is unsupported. After the invocation, XP2 reads
the current link's Next at 0x2a492fd and the signal's ring at 0x2a49314. Destruction
would have cleared Next in Unlink and ended the signal's lifetime.
See `tests/GameCore/Message/Handle.cpp` for lifetime and nested edits,
`tests/GameCore/Map/Instance.cpp` for live map edits, and
`tests/GameCore/Message/Collectors.cpp` for continuation and result ownership.

## Operation review

The grouping names are an index into reviewed code. They do not establish equivalence.
Const views and special member overloads share a name but keep their actual signatures
in the variant index. No class needed an explicit specialization in this set.

| Owner | RVAs | Operations | Findings and limits |
|---|---:|---:|---|
| DefinitionCollection | 1426 | 11 | Forward clear destroys each non-null row and retains storage. At checks the primary index. AtRow scans database IDs. The C++ sequence owns rows via unique_ptr. |
| DefinitionCollectionWithTypeIndex | 2257 | 18 | Append ignores null. The unsigned comparator at 0x22a7320 inserts before equal hashes. Find tries a primary index, then lower and upper bounds on the hash view. Name overloads hash first. FindIndex returns the row's own index or -1. |
| DefinitionReferenceCollection | 763 | 9 | Append retains duplicates and null. Contains compares pointer identity. Move transfers storage without deleting rows. |
| Signal | 189 | 1 | Each forwarding constructor copies a const callback into a temporary, constructs the typed ProtoSignal base, destroys the temporary and sets the derived vptr. The exception edge also destroys the temporary. C++ supplies this cleanup. |
| ProtoSignal | 2255 | 13 | All 52 Dispatch variants pin the current link, call CollectorInvocation for a live callable, branch on its result, pin the successor before releasing the current link and return the collector result. The two Result sites at 0x21a3700 and 0x2021560 cover empty and populated rings with copied aggregate returns. The latter also destroys the collector on unwind. Arguments use different registers, stack slots and copy constructors. Collector policies supply the continuation condition and result. A live handle requires its signal to outlive it. |
| Optional | 69 | 16 | Nine payload types. The validity flag and payload have independent lifetimes. Get returns storage without checking the flag. Scalar default and null construction write only the flag. Initialize scalar storage before reading or copying it. |
| ParentPtr | 49 | 14 | Five borrowed parent types. Null initialization, shallow copy, assignment with self check, pointer identity and const or mutable access. Destruction performs no release. |
| StaticRegistry | 40 | 2 | One guarded static vector owns unique pointers. After substituting the registered type, its constructor and the slow-path pointer argument, the 39 Register listings agree. The strict index retains the exact member signatures. Host allocation and exception handling use standard C++ facilities. |
| GameCore::AutoRegister | 39 | 1 | Every constructor tail-calls the matching Register specialization. History still uses its explicit ordered dispatcher bindings. The typed registry tests supply concrete dispatchers. |
| IndexList | 358 | 13 | Bounds checks use unsigned indices and return a real fallback reference. The enum reset at 0x2b43da0 passes the prior fallback. Numeric, Q8 and object DoReset replace it before consulting the catalog. Owned pointers require destruction and fresh empty slots. The template takes the catalog and getter as arguments. |
| WeightedVector | 297 | 24 | Weight location changes with value size. Signed greater-than orders descending, stable for equal weights. Value construction and unwind vary for strings, plots, pointers and Q8. Selection narrows the bound to 16 bits and subtracts full weights. Read and Write delegate vector storage and process row value before weight. |
| Queue | 83 | 28 | Range and element overloads stay separate. Move shifts in opposite directions depending on indices. RemoveAt at 0x2860110 skips shifting past the end but pops a nonempty tail. Remove by address, first value and all excluded values have different semantics. Node formatting is external. |
| RegionEvaluator | 30 | 16 | Both scans at 0x212cc50 and 0x283c780 clear slots, skip absent or mismatched plots, stop at capacity, OR all results and stable-sort the entire sequence. Reset clears readiness only. Version 1 stores player, region, sites, scratch and location flag. Map access is supplied as region size, plots and region lookup, replacing the original globals. The evaluation and scratch initialization functions are native inputs. |
| TPlotCoord2 | 12 | 8 | Q8 uses member construction, assignment and comparisons where integer coordinates use scalar instructions. Pointer conversions return the first component address. |
| DiplomaticRelationship | 6 | 1 | All constructors set the turn to -1. The value belongs to subsequent manager initialization. Optional storage records that distinction. |
| FactoryRepository | 4 | 4 | Lookup copies shared ownership or returns empty. Registration rejects null and preserves the first entry. |
| CoreComponent | 4 | 2 | The player constructor starts without a parent. The map constructor borrows the supplied parent. Both enable the component. |
| CoreComponentContainer | 19 | 9 | Game and map share a typed live array. Entry moves transfer ownership and copy the fixed name. Append hashes the full input. Destruction releases entries in reverse. |
| FAutoVariable | 16 | 8 | Reset and discard temporaries call type-specific construction and destruction. Stream operators differ by argument type. Delta forwarding stays with each existing owner. |
| FixedPointT | 37 | 30 | Copy and scalar conversion, signed comparisons, arithmetic, rounding, sign tests and percentage scaling with optional overflow reporting. |
| RecycledIDContainer | 60 | 20 | Governor and feature layout blocks own eight in-place objects each. Live links follow slot order. Feature placement takes the free head and removal returns a slot to the head. Raw layout lookup checks the full index before selecting a slot. |
| SparseAttributeTable | 21 | 18 | Existing typed table keeps index and coordinate overloads distinct. Const and mutable views share the same range. |
| Vector | 2 | 1 | Existing erase adapters return the successor. |

This is a behavioral reconstruction. Standard containers replace XP2 allocator layouts.
Roll providers, database rows, map access, binary streams, formatting and concrete
collector policies remain caller dependencies. The focused checks exercise shared
behavior with selected types. They do not execute all native instantiations or compare
host code generation byte for byte.


## Indexed definition comparators

[Comparator records](../../functions/definition_comparisons.tsv) identify each enclosing
member, immediate bound caller and getter. The 198 lookup operators already folded
into their enclosing functions remain there. The additional operators have these
DWARF lines in `Definition_Infrastructure.h` and GNU objdump results.

| Line | Operator | Count | Example | Behavior |
|---|---|---:|---|---|
| 287 | RowLessRow | 172 | 0x22a7320 | Call the left getter before the right getter, compare both hashes with unsigned `setb`. |
| 360 | RowLessKey | 37 | 0x1ff8320 | Compare the row hash with the supplied key using `setb`. |
| 365 | KeyLessRow | 37 | 0x1ff83e0 | Compare the row hash with the supplied key using `seta`. |

The first two callers are ASL lower-bound loops. The third is libc++ upper bound.
At 0x1ff8220, Find starts the second search at the first result, returning null
when the two iterators agree. At 0x22a6e40, push_back inserts at the lower bound.
The storage check builds the view through push_back and checks the order of
equal hashes alongside the unchanged primary order.

A Clang 18 probe compiled push_back for all 172 existing row types and Find for
the 37 types above with `-O1 -fno-inline -fPIC`. GNU objdump matched each operator's
instructions after resolving getter relocations and row aliases. KeyLessRow
reordered two independent register moves. This comparison covers comparator
code generation only. Runtime checks use selected rows and supplied data.

## Lifetime comparisons for the four added families

DWARF places the definitions in Optional.h line 15, GameCore_ParentPtr.h line 11
and StaticRegistry.h lines 16 and 36. The 197 original listings were compared against the pinned
cache before promotion. GNU objdump on small Clang probes built with
`-O2 -fPIC -fno-inline` gave the following comparisons.

* The caller at 0x2c12090 constructs a temporary parent pointer, assigns it, destroys
  it and then resets the component. An in-class defaulted destructor omitted the
  third call. A user-defined empty destructor preserved it and emitted the same
  single return as 0x243c670. The simulator archaeology component tracks the parent
  by unit ID and needs no release.
* The caller at 0x1fe2780 returns through the destination address and calls the
  Optional copy constructor on the field at offset 0x30. The probe reproduced this
  sequence. Move construction for a nontrivial 72-byte payload followed 0x2d38bf0,
  default construction, assignment, source clear and destination destruction on
  unwind. The string clear at 0x221f9a0 destroys its temporary on failure. The
  tests inject both failures and count remaining live objects.
* AutoRegister emitted a tail jump as at 0x29eb740. GetTypes registers vector
  destruction at exit at 0x29dbaa0. History walks entries in insertion order at
  0x29da220 and 0x29da470. Registration does not remove entries on destruction
  of the AutoRegister object. Tests cover duplicates and registry-owned lifetimes.

These comparisons use representative caller shapes and test payloads. They do
not establish binary compatibility or execute native dispatcher constructors.
