# Behavior tree storage

Run `python3 tools/blackboard_assembly.py` to check 620 addresses in 43
operations and regenerate the 236 normalized listings under
`target/templates/blackboard`. The DWARF methods from Blackboard.h,
BehaviorTreeUtility.h and BehaviorTreeData.h identify the owning class, arity and const overload.
Fourteen additional namespace stream operators use demangled ELF signatures
and the field layouts of their priority argument. The [records](../../functions/behavior_tree_storage.tsv)
include another 25 ordinary methods with individual RVA markers.

The twelve NodeDefinition::Get instantiations at BehaviorTreeData.h:259
return mutable SharedData<T> references. Each zero-extends the slot number,
multiplies by 16 and adds 8 to the definition base. The [creation records](../../functions/tree_creation.tsv)
cover all twelve. The factory scans nine possible slots even when a node
binds only a few of them. The simulator selects fields in the active NodeData
variant in native order. It rejects missing fields and wrong types where
XP2 performs unchecked address arithmetic. Const and unsigned fields contain
their canonical handle at offset zero to preserve aliasing without accessing
an inactive union member. NodeData retains its simulator variant tag.

The free list starts at -2. A live slot holds -1. Freeing a slot links it to
the old head without destroying its value. SharedData::Release retains its
pointer and index. Get only checks the pointer, invalid index and bounds.
A handle can still observe a released value and any later reuse of that
slot. The board's assignment at 0x26e71f0 copies the twelve source pointers
at offset 0x180 even though it also assigns the backing lists.

JobHolder has two integers and a borrowed job pointer. Its constructor at
0x26c5190 only clears the pointer. The native D1 and D2 symbols share a
one-byte return at 0x26c48b0. Vector destruction, clear and erase call the
empty range destroy at 0x26c73e0. AddJobs passes a stack record by reference
to push_back and returns its number. An out-of-line defaulted destructor
preserves nontrivial destruction and both aliases. GNU objdump on the
focused GCC build with -O1 -fcf-protection=none also showed a single ret
shared by D1 and D2. Standard vector callers may still issue the empty call.

The tests exercise real lists, jobs and version 3 streams with synthetic
definition hashes. Native sequence counts are unsigned words (0x26ced20).
The caller supplies catalog spans, the game turn and an optional tag hash
from the external string library. An absent hash denotes an empty tag.
Const and unsigned views share the existing typed backing lists. String
payloads and containers use standard library storage, with different
allocation behavior and string layout. The tests check logical state and
selected byte offsets. They do not compare a live engine save or run a
decision tree. No orders or RNG draws are generated.

## Generated declarations

The implementations in `native/src/GameCore/AI/BehaviorTree` cover the 43
template groups above. The generated classes supply the implicit slot copy
constructor and vector destructor and assignment operator. The 14 priority
stream overloads use XP2's catalog getters and Serialization helpers. The
stream, catalog and hash conversion calls still need linked implementations
for a runtime stream check. The native test currently checks no save bytes.

`NodeDefinition::Get` follows the unchecked nine-slot getter overlay. Callers
must supply the correct active field and index. The native test checks the
first and last addresses without reading through a different handle type.
At 0x26ee430 Reinit checks only the data type. The invalid-index check belongs
to Get. At 0x26e30a0 Get hashes even empty tags and checks length again after
insertion. The native test exercises the generated string table and board,
scalar and boolean lookups, unbound handles, priority ordering, and free-list
reuse and assignment. It does not exercise the private handle initializer
or a bound handle through the factory.

The `Types::Vector` bodies cover the default linear allocator paths used here.
The representative RVAs for allocation and growth are 0x26c81f0 and
0x26c8130. Element counts and allocation byte arithmetic are unsigned
32-bit, assuming representable allocations. As in XP2, callers must not
provide oversized or untrusted counts. The focused test uses the platform
heap substitute with native 16-byte alignment.
