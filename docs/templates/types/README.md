# GameCore type lookups

Review changes before refreshing with `--write`.

There are 11 operations with one normalized assembly variant each. The digest includes
the address, concrete signature, branches, data references and instructions.
Only the verified row, catalog getter and enum vary across overloads.

* The 57 hash queries use the primary row's hash for an in-range key.
  Otherwise the unsigned HashID predicate at 0x270bb90 accepts values
  above 2047, even absent hashes. Other misses return all ones.
* The 57 index queries return an in-range key without reading the slot.
  A hash hit returns the row's stored index. Other misses return -1.
* The 74 type names, 54 display names and four descriptions select
  GetTypeName, GetName and GetDescription respectively. A missing row
  returns the empty C string at .rodata 0x2dfcd52.
* Each of the 77 enum types has GetHash, GetIndex and GetName overloads.
  They obtain a typed collection through the corresponding
  GameCore::Definitions getter. Each of the 26 inventoried HashID wrappers
  tail calls an enum overload without changing the bits. The inner
  GetType...T templates take the collection and enum as in XP2.

The 231 ordinary overloads have individual RVA markers. The verifier
checks their signatures, catalog selection and template calls against
the native symbol and listing. The repository members and enum widths
come from DWARF.
