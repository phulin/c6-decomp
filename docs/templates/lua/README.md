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
  GetInstance is represented by one. The 90 protected host calls and HKS
  named closure registrations retain their pending assembly.
* **90 Args conversions**. Signed 32-bit narrowing precedes pushing integers
  into Lua. HashID converts through its existing integer operations. Q8
  conversion uses the existing float assignment arithmetic and scales by
  256 in single precision. String push uses the NUL-terminated data.

With a Lua 5.1 or LuaJIT runtime installed, configure with C6_CHECKS enabled,
build `check_lua_templates` and run `ctest --test-dir target/cpp -R lua_templates`.
The optional test uses a real Lua stack and representative derived types.
It exercises weak collection, pointer reuse, stack depth, protected errors,
virtual dispatch, scalar and string conversion and method registration.
The production build has no Lua link dependency. The API declarations target
the public Lua 5.1 ABI. The tests do not run Havok Script, the native game,
or every concrete binding. Game-specific members, derived initializers and
handlers remain separate pending functions. Longjmp behavior during VM
allocation failure and differences in VM numeric coercion are unverified.
