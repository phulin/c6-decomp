# Behavior tree storage

The DWARF methods from Blackboard.h,
BehaviorTreeUtility.h and BehaviorTreeData.h identify the owning class, arity and const overload.
Fourteen additional namespace stream operators use demangled ELF signatures
and the field layouts of their priority argument. The [records](../../functions/behavior_tree_storage.tsv)
include another 25 ordinary methods with individual RVA markers.

The twelve NodeDefinition::Get instantiations at BehaviorTreeData.h:259
return mutable SharedData<T> references. Each zero-extends the slot number,
multiplies by 16 and adds 8 to the definition base. The [creation records](../../functions/tree_creation.tsv)
cover all twelve. It rejects missing fields and wrong types where
XP2 performs unchecked address arithmetic. Const and unsigned fields contain
their canonical handle at offset zero to preserve aliasing without accessing
an inactive union member.

The free list starts at -2. A live slot holds -1. Freeing a slot links it to
the old head without destroying its value. SharedData::Release retains its
pointer and index. Get only checks the pointer, invalid index and bounds.
A handle can still observe a released value and any later reuse of that
slot. The board's assignment at 0x26e71f0 copies the twelve source pointers
at offset 0x180 even though it also assigns the backing lists.

Its constructor at
0x26c5190 only clears the pointer. The native D1 and D2 symbols share a
one-byte return at 0x26c48b0. Vector destruction, clear and erase call the
empty range destroy at 0x26c73e0. AddJobs passes a stack record by reference
to push_back and returns its number. An out-of-line defaulted destructor
preserves nontrivial destruction and both aliases. GNU objdump on the
focused GCC build with -O1 -fcf-protection=none also showed a single ret
shared by D1 and D2.

Native sequence counts are unsigned words (0x26ced20).

## Generated declarations

The 14 priority
stream overloads use XP2's catalog getters and Serialization helpers.

`NodeDefinition::Get` follows the unchecked nine-slot getter overlay.
At 0x26ee430 Reinit checks only the data type. The invalid-index check belongs
to Get. At 0x26e30a0 Get hashes even empty tags and checks length again after
insertion.

The `Types::Vector` bodies cover the default linear allocator paths used here.
The representative RVAs for allocation and growth are 0x26c81f0 and
0x26c8130. Element counts and allocation byte arithmetic are unsigned
32-bit, assuming representable allocations. As in XP2, callers must not
provide oversized or untrusted counts.
