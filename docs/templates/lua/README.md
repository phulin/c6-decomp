# Lua member dispatch and instance tables

Run `python3 -B tools/lua_template_assembly.py` with the XP2 evidence cache.
The same digest and membership checks run in `tools/inline_assembly.py`.
The local index under `target/templates/lua` contains 1,056 addresses and
387 assembly variants across 20 operations. Each address binds to one shared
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
* **139 static sites**. pRegister reuses the global and registers members
  on every call. The virtual form first ensures that the initializer exists.
  The argument index starts at one. The unused index passed to static
  GetInstance is represented by one. The 31 Register and 14 RegisterMethods
  sites pass their own pRegister and null context to CCallWithErrorHandling.
  Each distinct GOT reference is retained in the digest. All 45 RegisterMethod
  sites push a closure with zero upvalues and debug name `func`, then set
  the caller's field on the table at -2. The [registration records](../../functions/lua_registration.tsv)
  track the Lua 5.1 limits and checks for these 90 addresses.
* **90 Args conversions**. Signed 32-bit narrowing precedes pushing integers
  into Lua. HashID converts through its existing integer operations. Q8
  conversion uses the existing float assignment arithmetic and scales by
  256 in single precision. String push uses the NUL-terminated data.

## Registration checks

With a Lua 5.1 or LuaJIT runtime installed, configure with C6_CHECKS enabled,
build `check_lua_templates`, `check_lua_registration`, `check_lua_script_map`,
`check_lua_properties`, `check_lua_city` and `check_lua_unit`,
then run `ctest --test-dir target/cpp -R lua_`. The optional cargo test
`lua_templates` runs these executables. The simulator can link without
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

The [player tests](../../../tests/GameCore/Lua/ScriptMap.cpp) use live simulation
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

The [city tests](../../../tests/GameCore/Lua/City.cpp) exercise registered
CityManager calls with a live map, player rosters and scoped city components.
Build `check_lua_city` for these cases. Register XP1 City before publishing
the first city to include ChangeLoyalty. Keep the borrowed records alive
while Lua holds their wrappers. Bind the district placement world for district
lookups and the modifier object cache when game effects are present. The
city world supplies worker inputs, transfer views, damage effects and the
identity context. The fixture exercises an already allocated district and
a test modifier definition using the housing effect.

This is LuaJIT unit evidence. The host rejects invalid definition indices,
missing required bindings and a null modifier name with Lua errors. Native
failure behavior outside initialized inputs remains unverified. The build
queue adapter resolves coordinates to a plot index before invoking the
simulator. The religion implementation omits the pressure reason's
floating text.

## Unit bindings

The [unit checks](../../../tests/GameCore/Lua/Unit.cpp) register UnitManager in
LuaJIT and obtain live units through InitUnit. Bind ScriptMapBindings.units
to the lifetime manager for the map, upgrades to each player's existing
upgrade services and rebases to the movement managers for deployed units.
The grants roster supplies the experience views and ability definitions.
Keep these borrowed services alive during script execution. As with other
scoped objects, drop unit, ability and experience references when the unit
is destroyed. Delayed death keeps the unit on the roster.

The tests check Q8 and whole moves, placement, health and ability reports,
formation changes, both death modes and promotion selection with two gameplay
RNG draws. They use synthetic definitions. See the [function records](../../functions/lua_unit.tsv)
for the native addresses and limits. No live engine comparison was run.

## Player rosters

The [roster checks](../../../tests/GameCore/Lua/Roster.cpp) start from registered
Players in LuaJIT. City placement uses the map's founding world with worker
inputs and a city center. Bind its transfer world for destruction. Unit
creation uses the map's unit lifetime manager. The grant owner's unit manager
supplies training and cost inputs. The stats component links to its grant
owner and a mutable score view. Drop references to destroyed objects before
their addresses can be reused.

The checks cover sparse iteration, failed placement, capital selection,
placement with and without coordinates, training restrictions, strength
maxima, scenario score arithmetic and modifier attachment. These synthetic
cases consume no gameplay RNG. See the [function records](../../functions/lua_roster.tsv)
for limits. No live engine comparison was run.
