# XP2 unit command and operation destruction

The first two primary vtable slots of these handlers dispatch complete and
deleting destruction respectively. XP2 puts the family BaseHandler D2
directly into slot zero. Its entire body is a return. The derived deleting
entry saves the unadjusted object pointer, calls that family's D2 through
the PLT, restores the pointer and jumps to unsized operator delete.
The abstract command base has an unreachable deleting entry containing UD2.

Run `python3 tools/handler_assembly.py` with the XP2 class and graph caches.
For each [record](functions/unit_handler_lifetimes.tsv) the check follows
DWARF bases at offset zero and verifies the ELF entry, both slots and PLT
bindings. It compiles the defaulted definitions against the actual headers,
keeping the base and derived probes in separate translation units so the
base call stays visible. It rebinds the two direct relocations to XP2 and
compares all 18 bytes. Both emitted complete and base variants must tail
jump to the same empty base cleanup. A separate caller probe checks virtual
destruction with and without deletion and the derived pointer conversion.

The check uses Clang 18 on x86-64 Linux. Other compilers may use sized
delete or inline an empty destructor. Local handlers can hold additional
borrowed world state. This verifies the destructor interface and cleanup,
without claiming matching object sizes or unrelated vtable entries.
Operation BaseHandler is concrete in the local simulator so its native
abstract deleting trap remains pending. The unit upgrade operation has
additional local cleanup and is also excluded.

The HandlerLifetimes tests in the [command](../tests/GameCore/Unit/Commands/Handlers.cpp)
and [operation](../tests/GameCore/Unit/Operations/SkipTurn.cpp) suites reuse placement
storage after complete destruction and replace heap-owned handlers through
their base pointers. Run `python3 tools/special_members_test.py` for negative
tests of the assembly and ABI checks.
