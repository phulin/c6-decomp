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
bringing the total to 7,535 across 19 families.

* `addresses.tsv` maps each RVA to one named operation. A dash selects an existing
  separately tagged adapter. Otherwise the definition has a matching Linux XP2 template
  marker. Implicit special members point to the class declaration. `stitch_audit.py`
  enforces unique coverage and resolves lambda parents.
* `archetypes.tsv` records counts, a real member RVA, and a digest of every normalized
  signature, instruction, owner and address under that operation. Re-run with
  `--write` only after reviewing changes. `inline_assembly.py` checks these digests even
  when refreshing pending blocks.
* `target/templates/assembly.txt` gives a parameterized example for each of the 203
  named operations. `instances.tsv` resolves each RVA to its exact variant.
  `variants.tsv` and `variants.txt` retain all 392 strict variants and their overloads.
  Use `python3 -B tools/xp2.py 0x...` for original instruction addresses.
  Local labels replace PCs. $Self, $T0, $N and $Args denote the class, argument zero,
  inline capacity and dispatch pack. Indirect calls, cleanup, offsets, immediates,
  branch directions and non-vtable data references remain visible.

## Operation review

The grouping names are an index into reviewed code. They do not establish equivalence.
Const views and special member overloads share a name but keep their actual signatures
in the variant index. No class needed an explicit specialization in this set.

| Owner | RVAs | Operations | Findings and limits |
|---|---:|---:|---|
| DefinitionCollection | 1426 | 11 | Forward clear destroys each non-null row and retains storage. At checks the primary index. AtRow scans database IDs. The C++ sequence owns rows via unique_ptr. |
| DefinitionCollectionWithTypeIndex | 2011 | 15 | Append ignores null. The unsigned comparator at 0x22a7320 inserts before equal hashes. Find tries a primary index before an equal-range lookup. Name overloads hash first. FindIndex returns the row's own index or -1. |
| DefinitionReferenceCollection | 763 | 9 | Append retains duplicates and null. Contains compares pointer identity. Move transfers storage without deleting rows. |
| Signal | 189 | 1 | Each forwarding constructor copies a const callback into a temporary, constructs the typed ProtoSignal base, destroys the temporary and sets the derived vptr. The exception edge also destroys the temporary. C++ supplies this cleanup. |
| ProtoSignal | 2255 | 13 | All 52 Dispatch variants pin the current link, call CollectorInvocation for a live callable, branch on its result, pin the successor before releasing the current link and return the collector result. The two Result sites at 0x21a3700 and 0x2021560 cover empty and populated rings with copied aggregate returns. The latter also destroys the collector on unwind. Arguments use different registers, stack slots and copy constructors. Collector policies supply the continuation condition and result. A live handle requires its signal to outlive it. |
| IndexList | 358 | 13 | Bounds checks use unsigned indices and return a real fallback reference. The enum reset at 0x2b43da0 passes the prior fallback. Numeric, Q8 and object DoReset replace it before consulting the catalog. Owned pointers require destruction and fresh empty slots. The template takes the catalog and getter as arguments. |
| WeightedVector | 297 | 24 | Weight location changes with value size. Signed greater-than orders descending, stable for equal weights. Value construction and unwind vary for strings, plots, pointers and Q8. Selection narrows the bound to 16 bits and subtracts full weights. Read and Write delegate vector storage and process row value before weight. |
| Queue | 83 | 28 | Range and element overloads stay separate. Move shifts in opposite directions depending on indices. RemoveAt at 0x2860110 skips shifting past the end but pops a nonempty tail. Remove by address, first value and all excluded values have different semantics. Node formatting is external. |
| RegionEvaluator | 30 | 16 | Both scans at 0x212cc50 and 0x283c780 clear slots, skip absent or mismatched plots, stop at capacity, OR all results and stable-sort the entire sequence. Reset clears readiness only. Version 1 stores player, region, sites, scratch and location flag. Map access is supplied as region size, plots and region lookup, replacing the original globals. The evaluation and scratch initialization functions are native inputs. |
| TPlotCoord2 | 12 | 8 | Q8 uses member construction, assignment and comparisons where integer coordinates use scalar instructions. Pointer conversions return the first component address. |
| DiplomaticRelationship | 6 | 1 | All constructors set the turn to -1. The value belongs to subsequent manager initialization. Optional storage records that distinction. |
| FactoryRepository | 4 | 4 | Lookup copies shared ownership or returns empty. Registration rejects null and preserves the first entry. |
| CoreComponent | 2 | 2 | Existing parent attachment and destruction paths retain their own markers. |
| CoreComponentContainer | 10 | 7 | Count, index lookup and editing differ by owner type. Registration and name lookup use the existing component adapters. |
| FAutoVariable | 14 | 8 | Reset and discard temporaries call type-specific construction and destruction. Stream operators differ by argument type. Delta forwarding stays with each existing owner. |
| FixedPointT | 4 | 4 | Existing typed arithmetic preserves signed shifts, rounding, float conversion and sticky overflow. |
| RecycledIDContainer | 48 | 20 | Shared slot masking, capacity and free-slot order. Existing owner adapters retain object allocation, destruction, generation and iterator behavior. |
| SparseAttributeTable | 21 | 18 | Existing typed table keeps index and coordinate overloads distinct. Const and mutable views share the same range. |
| Vector | 2 | 1 | Existing erase adapters return the successor. |

This is a behavioral reconstruction. Standard containers replace XP2 allocator layouts.
Roll providers, database rows, map access, binary streams, formatting and concrete
collector policies remain caller dependencies. The focused checks exercise shared
behavior with selected types. They do not execute all native instantiations or compare
host code generation byte for byte.
