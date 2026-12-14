# Requirement teardown

The [cleanup records](functions/requirement_cleanup.tsv) distinguish a complete
destructor from a deleting entry even when both map to the same C++ member.
For implicit destructors the original addresses appear immediately above the
owning class. For explicit cleanup they appear above the destructor body.
An inherited or folded complete slot can have its own record on a base class.

Run `python3 -B tools/requirement_cleanup.py` with the configured CMake build
directory in `C6_BUILD`. The check uses the pinned GNU listing, ELF, DWARF and
slot indexes. It compiles the translation units that emit the vtables and
compares the deleting entries byte for byte after relocating the calls to
the corresponding complete slot and unsized delete. Two abstract classes
have trap entries. Separate caller probes cover complete and deleting dispatch
through each of the five direct native bases.

For complete destructors the check follows native member addresses, including
stack spills, through unsubscribe, reverse member destruction and the tail
transfer to the base. It traces emitted host destructor calls to the shared
base implementations. It also checks selected boundaries such as dropping
the listener before releasing the inner set. There is no byte comparison of
complete bodies using different host types.

The six requirements with GameCore message handles explicitly unsubscribe
in XP2 order before automatic member destruction. Other families store
disconnect closures in the requirement, in shared player, city and governor
bases, or in plot subscriptions. A closure can represent several engine
events, and several closures can represent one event. The checks cover
teardown of registered listeners. They do not establish parity for event
production, every callback binding, storage layout or exception unwinding.

The [registry records](functions/requirement_registry_cleanup.tsv) cover
both definition interfaces, the library and system shutdown. The same audit
checks the member receivers in the GNU listing, DWARF bases, Clang vtable
relocations, complete calls and deleting entry bytes. The library indexes
the global registries without taking ownership. It releases its own set
factories before leaf factories, in reverse registration order within each.
Simulator constructors that capture gameplay queries remain separate
bindings on the system. They are released between the embedded library and
the temporary requirement owners. The weak lists and definition maps follow.
The check does not compare host hash table internals or allocator layout.

The [collection checks](functions/requirement_lifetimes.tsv) use message
handles attached to the local signal adapter. A child set and collection
stay alive until their listeners have been removed. The check exercises
release during a dispatch snapshot, when a pending callback must be skipped.
