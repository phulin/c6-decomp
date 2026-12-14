# Definition row lifetimes

The [row lifetime records](functions/definition_row_lifetimes.tsv) and six
[research constructors](functions/definition_rows.tsv) cover 894 XP2 addresses
across 299 rows. There are 299 constructors, 296 complete destructors and
299 deleting destructors. The complete destructor slots for
Resource_Distribution, Resource_SeaLuxury and Resource_SeaStrategic point
directly to IProperties at 0x26411f0.

The native constructors call the base and construct strings, optional values
and reference collections in DWARF order. They leave scalars and reference
pointers untouched. The simulator preserves this for 86 rows. The other 213
retain their catalog adapters' zero and null member defaults, including for
standalone construction outside a builder. Destruction reverses the order
for nontrivial members. The native deleting entries then release storage with
global delete.

Run `python3 tools/row_lifetimes.py` to compare the pinned DWARF fields, ELF
symbols, vtable slots and GNU objdump listings. The check follows member
addresses through registers and stack spills. It matches cleanup blocks to
reverse member destruction sequences and checks that they resume unwinding.
It does not decode exception table edges.

The verifier compiles the production sources and a separate C++ model
derived from DWARF, using the simulator's value types and documented scalar
defaults. It compares all instruction bytes and relocations for the five
Itanium constructor and destructor variants per row. Clang caller probes
verify placement construction, virtual destruction and deletion. XP2 emits
C2 and D2 entries where current compilers can emit aliases. The simulator
uses standard library strings, optional values and vectors, and inherits
IProperties destroying delete. These checks do not establish native layout,
allocation or instruction identity with XP2.

The `definition_row_lifetimes` check constructs each concrete type on the
stack and heap, checks initially unbound properties and dynamic type, and
deletes through the base. Run under AddressSanitizer to check resource
disposal. For stock database loading and archived graph comparison, run
`python3 tests/research_init.py target/cpp/check_research_init` with the
local XP2 batch 8258 capture.
