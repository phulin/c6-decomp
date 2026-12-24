# Lua member dispatch and instance tables

Run `python3 -B tools/lua_template_assembly.py` with the XP2 evidence cache.
The local index under `target/templates/lua` contains 1,056 addresses and
387 assembly variants across 20 operations. The digest retains the DWARF declaration or
namespace ELF signature, normalized instructions and address. Virtual push
and registration variants retain separate initializer data references.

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
  The __instances table has weak values and uses object addresses as keys. A virtual initializer
  is shared across states for each specialization, while tables belong to
  the Lua state. The two shared type checks have ordinary RVA markers.
* **139 static sites**. pRegister reuses the global and registers members
  on every call. The virtual form first ensures that the initializer exists.
  The argument index starts at one. The unused index passed to static
  GetInstance is represented by one. The 31 Register and 14 RegisterMethods
  sites pass their own pRegister and null context to CCallWithErrorHandling.
  Each distinct GOT reference is retained in the digest. The [registration records](../../functions/lua_registration.tsv)
  track the Lua 5.1 limits and checks for these 90 addresses.
* **90 Args conversions**. Signed 32-bit narrowing precedes pushing integers
  into Lua. HashID converts through its existing integer operations. Q8
  conversion uses the existing float assignment arithmetic and scales by
  256 in single precision. String push uses the NUL-terminated data.

## Registration checks

The verifier resolves ELF GOT loads and 120 constructor vtable slots against
DWARF, reads field names from the image and follows base registrations. Seven capture a helper closure. IMapPlot writes
IsCoastalLand twice.

Registration does not establish callback behavior. Pending targets retain
their assembly and abort on invocation. Protected registration
throws on failure after restoring the stack.

This is LuaJIT unit evidence.

## Player rosters

See the [function records](../../functions/lua_roster.tsv)
for limits.
