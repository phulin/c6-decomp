# Requirement teardown

The [cleanup records](functions/requirement_cleanup.tsv) distinguish a complete
destructor from a deleting entry even when both map to the same C++ member.
For implicit destructors the original addresses appear immediately above the
owning class. For explicit cleanup they appear above the destructor body.
An inherited or folded complete slot can have its own record on a base class.

Two abstract classes
have trap entries. Separate caller probes cover complete and deleting dispatch
through each of the five direct native bases.

The six requirements with GameCore message handles explicitly unsubscribe
in XP2 order before automatic member destruction. Other families store
disconnect closures in the requirement, in shared player, city and governor
bases, or in plot subscriptions. A closure can represent several engine
events, and several closures can represent one event.

The [registry records](functions/requirement_registry_cleanup.tsv) cover
both definition interfaces, the library and system shutdown. The same audit
checks the member receivers in the GNU listing, DWARF bases, Clang vtable
relocations, complete calls and deleting entry bytes. The library indexes
the global registries without taking ownership. It releases its own set
factories before leaf factories, in reverse registration order within each. The weak lists and definition maps follow.

A child set and collection
stay alive until their listeners have been removed.
