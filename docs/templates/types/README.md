# GameCore type lookups

Run `python3 -B tools/type_assembly.py` to check the 471 namespace RVAs
in the scaffold inventory and the 32 enum overloads originally modeled
by local simulator adapters. It also writes the normalized listings and full
concrete signatures to `target/templates/types`. The same checks run inside
`tools/inline_assembly.py`. Review changes before refreshing with `--write`.

There are 11 operations with one normalized assembly variant each.
The ELF symbols supply the namespace signatures. The verifier checks 77
enum and definition pairs against the typed C++ bindings, the 4-byte
DWARF enums and the called collection and row members. The digest includes
the address, concrete signature, branches, data references and instructions.
Only the verified row, catalog getter and enum vary across overloads.

* The 57 hash queries use the primary row's hash for an in-range key.
  Otherwise the unsigned HashID predicate at 0x270bb90 accepts values
  above 2047, even absent hashes. Other misses return all ones.
* The 57 index queries return an in-range key without reading the slot.
  A hash hit returns the row's stored index. Other misses return -1.
* The 74 type names, 54 display names and four descriptions select
  GetTypeName, GetName and GetDescription respectively. A missing row
  returns the empty C string at .rodata 0x2dfcd52. A present row's
  borrowed pointer is returned unchanged, including null.
* Each of the 77 enum types has GetHash, GetIndex and GetName overloads.
  They obtain a typed collection through the corresponding
  GameCore::Definitions getter. Each of the 26 inventoried HashID wrappers
  tail calls an enum overload without changing the bits. The inner
  GetType...T templates take the collection and enum as in XP2.

The 231 ordinary overloads have individual RVA markers. The verifier
checks their signatures, catalog selection and template calls against
the native symbol and listing. The repository members and enum widths
come from DWARF. Simulator subsystems that run on separately supplied
rules retain local helpers for those inputs.

`check_type_lookups` populates one catalog at a time in a context-owned
repository. It calls the enum overloads and HashID templates for all 77
row types and compares the results with the actual row getters. Unit
and Continent cases exercise hash boundaries, nulls, duplicate hashes
and borrowed strings. The fixture uses synthetic rows and does not
execute the original engine.
