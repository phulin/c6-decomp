# Definition row lifetimes

The [row lifetime records](functions/definition_row_lifetimes.tsv) and six
[research constructors](functions/definition_rows.tsv) cover 894 XP2 addresses
across 299 rows. There are 299 constructors, 296 complete destructors and
299 deleting destructors. The complete destructor slots for
Resource_Distribution, Resource_SeaLuxury and Resource_SeaStrategic point
directly to IProperties at 0x26411f0.

The native constructors call the base and construct strings, optional values
and reference collections in DWARF order. They leave scalars and reference
pointers untouched. Destruction reverses the order
for nontrivial members. The native deleting entries then release storage with
global delete.

Run `python3 tools/row_lifetimes.py` to compare the pinned DWARF fields, ELF
symbols, vtable slots and GNU objdump listings.

XP2 emits
C2 and D2 entries where current compilers can emit aliases. These checks do not establish native layout,
allocation or instruction identity with XP2.
