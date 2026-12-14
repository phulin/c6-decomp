# Definition row lifetimes

[255 XP2 addresses](functions/definition_row_lifetimes.tsv) cover 86 row
constructors, 83 complete destructors and 86 deleting destructors. The
complete destructor slots for Resource_Distribution, Resource_SeaLuxury and
Resource_SeaStrategic point directly to IProperties at 0x26411f0.

The out-of-line defaulted constructors preserve default initialization even
when callers write `Row{}`. Read scalar and reference pointer fields only after
the corresponding setters run. The native constructors call the base and
construct strings, optional values and reference collections in DWARF order.
Destruction reverses the order for nontrivial members. The deleting entries
then release storage with global delete.

Run `python3 tools/row_lifetimes.py` to compare the pinned DWARF fields, ELF
symbols, vtable slots and GNU objdump listings. The check follows member
addresses through registers and stack spills. It matches cleanup blocks to
reverse member destruction sequences and checks that they resume unwinding.
It does not decode exception table edges. Clang caller probes verify placement
construction, virtual destruction and deletion. XP2 emits C2 and D2 entries
where current compilers can emit aliases. The simulator uses standard library
strings, optional values and vectors, and inherits IProperties destroying
delete. Layout, allocation details and generated bodies can differ.

The `definition_row_lifetimes` check constructs each concrete type on the
stack and heap, checks initially unbound properties and dynamic type, and
deletes through the base. Run under AddressSanitizer to check resource
disposal. These are synthetic lifetime tests and static comparisons.
