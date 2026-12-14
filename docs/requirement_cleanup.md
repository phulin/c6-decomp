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

The [registry records](functions/requirement_registry_cleanup.tsv) retain
partial status for different destruction order, omitted interface bases and
absent virtual slots. The system trims expired sets and leaves before its
members release temporary owners. The host factory registry is a base and
outlives those members. XP2 destroys its embedded registry first.
