# Lua member dispatch and instance tables

Run `python3 -B tools/lua_template_assembly.py` with the XP2 evidence cache.
The same digest and membership checks run in `tools/inline_assembly.py`.
The local index under `target/templates/lua` contains 966 addresses and
340 assembly variants across 16 operations. Each address binds to one shared
definition through the two TSVs. The digest retains the DWARF declaration or
namespace ELF signature, normalized instructions and address. Virtual push
and registration variants retain separate initializer data references.
Use `--write` only after reviewing new variants.

* **405 MethodWrapper calls**. The verifier compares the ordered conversion
  calls to the DWARF member pointer, checks the return conversion, constness,
  original overload arity, receiver lookup and indirect call. Lines 42–54 of
  Lua_MethodWrapper.h handle const results, 60–70 mutable results, and 94–104
  mutable void calls. The six-argument Q8 return at 0x27aca50 uses a spilled
  member pointer. The five string results have normal and unwind destruction,
  e.g. 0x27a1120. The C++ temporary owns its storage through the push.
* **237 ScopedVirtualInstance and 185 ScopedInstance sites**. GetInstance
  saves the stack depth, checks the inherited TypeName and reads light userdata
  from __instance. The city growth and religion checks at 0x2ca5650 and
  0x2ca6370 inline the constants from 0x2ca5510 and 0x2ca6330. Missing
  argument one raises a distinct error. Other required misses dispatch to
  HandleMissingInstance. Push publishes the global before pushing methods.
  The __instances table has weak values and uses object addresses as keys.
  The wrapper references the methods through __index. A virtual initializer
  is shared across states for each specialization, while tables belong to
  the Lua state. The two shared type checks have ordinary RVA markers.
* **49 static sites**. pRegister reuses the global and registers members
  on every call. The virtual form first ensures that the initializer exists.
  The argument index starts at one. The unused index passed to static
  GetInstance is represented by one. The 90 protected calls and closure
  registrations have separate [records](../../functions/lua_registration.tsv).
* **90 Args conversions**. Signed 32-bit narrowing precedes pushing integers
  into Lua. HashID converts through its existing integer operations. Q8
  conversion uses the existing float assignment arithmetic and scales by
  256 in single precision. String push uses the NUL-terminated data.

## Registration checks

With a Lua 5.1 or LuaJIT runtime installed, configure with C6_CHECKS enabled,
build `check_lua_templates`, `check_lua_registration` and `check_lua_script_map`,
then run `ctest --test-dir target/cpp -R lua_`. The optional cargo test
`lua_templates` runs these three executables. The simulator can link without
a VM because CMake isolates Lua objects in their own unity batches.

Run `python3 -B tools/lua_registration.py` with the pinned evidence cache
and image. Pass `--image` for a linked checkout with a different asset path.
Only use `--write` to regenerate the test fixture after reviewing the changes.
The verifier resolves ELF GOT loads and 120 constructor vtable slots against
DWARF, reads field names from the image and follows base registrations.
The LuaJIT test observes each table write with `__newindex` and compares
callback pointers in order. The 154 PushMethods, 51 RegisterMembers and
four standalone pRegister bodies write 2,321 fields before inherited calls
with GameCoreState present. Seven capture a helper closure. IMapPlot writes
IsCoastalLand twice. The tests also cover absent and false GameCoreState,
global table reuse, virtual initializer reuse, stack depth and errors.

The [player tests](../../../tests/c6/lua_script_map.cpp) use live simulation
state through ScriptMapBindings. Keep the bound map, roster and river manager
alive while the VM holds references. The typed four-byte player views mirror
GetPlayerToID on lookup. GetPlayerReference takes the state explicitly to
select its game. The script test exercises all 64 player, configuration and
visibility slots, team order, map callbacks and map RNG consumption.
The [builder tests](../../functions/lua_map_builders.tsv) also cover three
cliff directions, continents, lowlands, ice, floodplain generation and
improvement changes. Bind the terrain manager on the map for lowlands and
ice. For floodplains, keep the river manager and its FloodSettings alive
on the same map and assign ScriptMapBindings::flood_settings before use.

Registration does not establish callback behavior. Pending targets retain
their assembly and abort on invocation. The tests use the public Lua 5.1
ABI. HKS debug names, native host logging, VM allocation failures and
differences in numeric coercion remain unverified. Protected registration
throws on failure after restoring the stack. The cache Game table requires
a separate clock and PCG32 supplied through IGame::cacheRandom.
