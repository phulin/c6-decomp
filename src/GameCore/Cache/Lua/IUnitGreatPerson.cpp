#include "GameCore/Cache/Lua/IUnitGreatPerson.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b0a40
void IUnitGreatPerson::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IUnitGreatPerson>();
}

// Linux XP2 RVA 0x27b0ac0
void IUnitGreatPerson::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "IsGreatPerson", lIsGreatPerson);
    GameCore::Lua::detail::setMethod(L, t, "GetIndividual", lGetIndividual);
    GameCore::Lua::detail::setMethod(L, t, "GetClass", lGetClass);
    GameCore::Lua::detail::setMethod(L, t, "GetActionCharges", lGetActionCharges);
    GameCore::Lua::detail::setMethod(L, t, "HasPassiveEffect", lHasPassiveEffect);
    GameCore::Lua::detail::setMethod(L, t, "GetPassiveNameText", lGetPassiveNameText);
    GameCore::Lua::detail::setMethod(L, t, "GetPassiveEffectText", lGetPassiveEffectText);
    GameCore::Lua::detail::setMethod(L, t, "GetActivationHighlightPlots", lGetActivationHighlightPlots);
    GameCore::Lua::detail::setMethod(L, t, "GetAreaHighlightPlots", lGetAreaHighlightPlots);
    GameCore::Lua::detail::setMethod(L, t, "GetUnit", lGetUnit);
}

// XP2 pending 0x27b0c90
int32_t IUnitGreatPerson::lGetPassiveNameText(lua_State * L) {
    /* XP2 assembly
    0x27b0c90: push   r14
    0x27b0c92: push   rbx
    0x27b0c93: push   rax
    0x27b0c94: mov    rbx,rdi
    0x27b0c97: mov    esi,0x1
    0x27b0c9c: mov    edx,0x1
    0x27b0ca1: call   1fb7010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0ca6: mov    r14,rsp
    0x27b0ca9: mov    rdi,r14
    0x27b0cac: mov    rsi,rax
    0x27b0caf: call   1e4b780 <GameCore::Cache::Unit::GreatPerson::GetPassiveNameText() const@plt>
    0x27b0cb4: mov    rdi,r14
    0x27b0cb7: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b0cbc: mov    rdi,rbx
    0x27b0cbf: mov    rsi,rax
    0x27b0cc2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27b0cc7: mov    rdi,rsp
    0x27b0cca: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27b0ccf: mov    eax,0x1
    0x27b0cd4: add    rsp,0x8
    0x27b0cd8: pop    rbx
    0x27b0cd9: pop    r14
    0x27b0cdb: ret
    0x27b0cdc: mov    rbx,rax
    0x27b0cdf: mov    rdi,rsp
    0x27b0ce2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27b0ce7: mov    rdi,rbx
    0x27b0cea: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27b0c90);
}

// XP2 pending 0x27b0cf0
int32_t IUnitGreatPerson::lGetPassiveEffectText(lua_State * L) {
    /* XP2 assembly
    0x27b0cf0: push   r14
    0x27b0cf2: push   rbx
    0x27b0cf3: push   rax
    0x27b0cf4: mov    rbx,rdi
    0x27b0cf7: mov    esi,0x1
    0x27b0cfc: mov    edx,0x1
    0x27b0d01: call   1fb7010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0d06: mov    r14,rsp
    0x27b0d09: mov    rdi,r14
    0x27b0d0c: mov    rsi,rax
    0x27b0d0f: call   1ea0760 <GameCore::Cache::Unit::GreatPerson::GetPassiveEffectText() const@plt>
    0x27b0d14: mov    rdi,r14
    0x27b0d17: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b0d1c: mov    rdi,rbx
    0x27b0d1f: mov    rsi,rax
    0x27b0d22: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27b0d27: mov    rdi,rsp
    0x27b0d2a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27b0d2f: mov    eax,0x1
    0x27b0d34: add    rsp,0x8
    0x27b0d38: pop    rbx
    0x27b0d39: pop    r14
    0x27b0d3b: ret
    0x27b0d3c: mov    rbx,rax
    0x27b0d3f: mov    rdi,rsp
    0x27b0d42: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27b0d47: mov    rdi,rbx
    0x27b0d4a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27b0cf0);
}

// XP2 pending 0x27b0d50
int32_t IUnitGreatPerson::lGetActivationHighlightPlots(lua_State * L) {
    /* XP2 assembly
    0x27b0d50: push   rbp
    0x27b0d51: push   r15
    0x27b0d53: push   r14
    0x27b0d55: push   rbx
    0x27b0d56: sub    rsp,0x428
    0x27b0d5d: mov    r14,rdi
    0x27b0d60: mov    esi,0x1
    0x27b0d65: mov    edx,0x1
    0x27b0d6a: call   1fb7010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0d6f: mov    rbx,rax
    0x27b0d72: mov    esi,0x2
    0x27b0d77: mov    edx,0xffffffff
    0x27b0d7c: mov    rdi,r14
    0x27b0d7f: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x27b0d84: mov    ebp,eax
    0x27b0d86: mov    r15,rsp
    0x27b0d89: mov    rdi,r15
    0x27b0d8c: call   1e39f70 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::Vector()@plt>
    0x27b0d91: mov    rdi,rbx
    0x27b0d94: mov    rsi,r15
    0x27b0d97: mov    edx,ebp
    0x27b0d99: call   1e8ffe0 <GameCore::Cache::Unit::GreatPerson::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const@plt>
    0x27b0d9e: mov    rdi,rsp
    0x27b0da1: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0da6: test   eax,eax
    0x27b0da8: je     27b0e07
    0x27b0daa: mov    rdi,rsp
    0x27b0dad: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0db2: xor    edx,edx
    0x27b0db4: mov    rdi,r14
    0x27b0db7: mov    esi,eax
    0x27b0db9: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b0dbe: mov    rdi,rsp
    0x27b0dc1: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0dc6: test   eax,eax
    0x27b0dc8: jle    27b0e07
    0x27b0dca: xor    ebx,ebx
    0x27b0dcc: mov    r15,rsp
    0x27b0dcf: nop
    0x27b0dd0: mov    rdi,r15
    0x27b0dd3: mov    rsi,rbx
    0x27b0dd6: call   1f94bd0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27b0ddb: mov    esi,DWORD PTR [rax]
    0x27b0ddd: mov    rdi,r14
    0x27b0de0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b0de5: add    rbx,0x1
    0x27b0de9: mov    esi,0xfffffffe
    0x27b0dee: mov    rdi,r14
    0x27b0df1: mov    edx,ebx
    0x27b0df3: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b0df8: mov    rdi,r15
    0x27b0dfb: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0e00: cdqe
    0x27b0e02: cmp    rbx,rax
    0x27b0e05: jl     27b0dd0
    0x27b0e07: mov    rdi,rsp
    0x27b0e0a: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b0e0f: mov    eax,0x1
    0x27b0e14: add    rsp,0x428
    0x27b0e1b: pop    rbx
    0x27b0e1c: pop    r14
    0x27b0e1e: pop    r15
    0x27b0e20: pop    rbp
    0x27b0e21: ret
    0x27b0e22: jmp    27b0e24
    0x27b0e24: mov    rbx,rax
    0x27b0e27: mov    rdi,rsp
    0x27b0e2a: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b0e2f: mov    rdi,rbx
    0x27b0e32: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27b0d50);
}

// XP2 pending 0x27b0e40
int32_t IUnitGreatPerson::lGetAreaHighlightPlots(lua_State * L) {
    /* XP2 assembly
    0x27b0e40: push   r15
    0x27b0e42: push   r14
    0x27b0e44: push   rbx
    0x27b0e45: sub    rsp,0x430
    0x27b0e4c: mov    r14,rdi
    0x27b0e4f: mov    esi,0x1
    0x27b0e54: mov    edx,0x1
    0x27b0e59: call   1fb7010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0e5e: mov    rbx,rax
    0x27b0e61: lea    r15,[rsp+0x8]
    0x27b0e66: mov    rdi,r15
    0x27b0e69: call   1e39f70 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::Vector()@plt>
    0x27b0e6e: mov    rdi,rbx
    0x27b0e71: mov    rsi,r15
    0x27b0e74: call   1e1ead0 <GameCore::Cache::Unit::GreatPerson::GetAreaHighlightPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&) const@plt>
    0x27b0e79: lea    rdi,[rsp+0x8]
    0x27b0e7e: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0e83: test   eax,eax
    0x27b0e85: je     27b0ef7
    0x27b0e87: lea    rdi,[rsp+0x8]
    0x27b0e8c: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0e91: xor    edx,edx
    0x27b0e93: mov    rdi,r14
    0x27b0e96: mov    esi,eax
    0x27b0e98: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b0e9d: lea    rdi,[rsp+0x8]
    0x27b0ea2: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0ea7: test   eax,eax
    0x27b0ea9: jle    27b0ef7
    0x27b0eab: xor    ebx,ebx
    0x27b0ead: lea    r15,[rsp+0x8]
    0x27b0eb2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b0ec0: mov    rdi,r15
    0x27b0ec3: mov    rsi,rbx
    0x27b0ec6: call   1f94bd0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27b0ecb: mov    esi,DWORD PTR [rax]
    0x27b0ecd: mov    rdi,r14
    0x27b0ed0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b0ed5: add    rbx,0x1
    0x27b0ed9: mov    esi,0xfffffffe
    0x27b0ede: mov    rdi,r14
    0x27b0ee1: mov    edx,ebx
    0x27b0ee3: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b0ee8: mov    rdi,r15
    0x27b0eeb: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0ef0: cdqe
    0x27b0ef2: cmp    rbx,rax
    0x27b0ef5: jl     27b0ec0
    0x27b0ef7: lea    rdi,[rsp+0x8]
    0x27b0efc: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b0f01: mov    eax,0x1
    0x27b0f06: add    rsp,0x430
    0x27b0f0d: pop    rbx
    0x27b0f0e: pop    r14
    0x27b0f10: pop    r15
    0x27b0f12: ret
    0x27b0f13: jmp    27b0f15
    0x27b0f15: mov    rbx,rax
    0x27b0f18: lea    rdi,[rsp+0x8]
    0x27b0f1d: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b0f22: mov    rdi,rbx
    0x27b0f25: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27b0e40);
}

// XP2 pending 0x27b0f30
int32_t IUnitGreatPerson::lGetUnit(lua_State * L) {
    /* XP2 assembly
    0x27b0f30: push   rbx
    0x27b0f31: mov    rbx,rdi
    0x27b0f34: mov    esi,0x1
    0x27b0f39: mov    edx,0x1
    0x27b0f3e: call   1fb7010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0f43: mov    rdi,rax
    0x27b0f46: call   1ec3870 <GameCore::Cache::Unit::GreatPerson::GetUnit() const@plt>
    0x27b0f4b: mov    rdi,rbx
    0x27b0f4e: mov    rsi,rax
    0x27b0f51: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27b0f56: mov    eax,0x1
    0x27b0f5b: pop    rbx
    0x27b0f5c: ret
    */
    xp2::unimplemented(0x27b0f30);
}

// Linux XP2 RVA 0x27b0f60
IUnitGreatPerson::IUnitGreatPerson() = default;

// XP2 pending 0x27b0f80
int32_t IUnitGreatPerson::lIsGreatPerson(lua_State * L) {
    /* XP2 assembly
    0x27b0f80: mov    rsi,QWORD PTR [rip+0x136c0f1]        # 3b1d078 <GameCore::Cache::Unit::GreatPerson::IsGreatPerson() const+0x1319c48>
    0x27b0f87: xor    edx,edx
    0x27b0f89: jmp    1f87690 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::GreatPerson::*)() const)@plt>
    */
    xp2::unimplemented(0x27b0f80);
}

// XP2 pending 0x27b0f90
int32_t IUnitGreatPerson::lGetIndividual(lua_State * L) {
    /* XP2 assembly
    0x27b0f90: mov    rsi,QWORD PTR [rip+0x13602b9]        # 3b11250 <GameCore::Cache::Unit::GreatPerson::GetIndividual() const+0x130e060>
    0x27b0f97: xor    edx,edx
    0x27b0f99: jmp    1eeac20 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::BasicLuaMethod<GameCore::GreatPersonIndividualTypes>(lua_State*, GameCore::GreatPersonIndividualTypes (GameCore::Cache::Unit::GreatPerson::*)() const)@plt>
    */
    xp2::unimplemented(0x27b0f90);
}

// XP2 pending 0x27b0fa0
int32_t IUnitGreatPerson::lGetClass(lua_State * L) {
    /* XP2 assembly
    0x27b0fa0: mov    rsi,QWORD PTR [rip+0x136d2f1]        # 3b1e298 <GameCore::Cache::Unit::GreatPerson::GetClass() const+0x131b098>
    0x27b0fa7: xor    edx,edx
    0x27b0fa9: jmp    1ee0f80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::BasicLuaMethod<GameCore::GreatPersonClassTypes>(lua_State*, GameCore::GreatPersonClassTypes (GameCore::Cache::Unit::GreatPerson::*)() const)@plt>
    */
    xp2::unimplemented(0x27b0fa0);
}

// XP2 pending 0x27b0fb0
int32_t IUnitGreatPerson::lGetActionCharges(lua_State * L) {
    /* XP2 assembly
    0x27b0fb0: mov    rsi,QWORD PTR [rip+0x1361df1]        # 3b12da8 <GameCore::Cache::Unit::GreatPerson::GetActionCharges() const+0x130fb98>
    0x27b0fb7: xor    edx,edx
    0x27b0fb9: jmp    1ee35a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::GreatPerson::*)() const)@plt>
    */
    xp2::unimplemented(0x27b0fb0);
}

// XP2 pending 0x27b0fc0
int32_t IUnitGreatPerson::lHasPassiveEffect(lua_State * L) {
    /* XP2 assembly
    0x27b0fc0: mov    rsi,QWORD PTR [rip+0x13585c1]        # 3b09588 <GameCore::Cache::Unit::GreatPerson::HasPassiveEffect() const+0x1306368>
    0x27b0fc7: xor    edx,edx
    0x27b0fc9: jmp    1f87690 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::GreatPerson::*)() const)@plt>
    */
    xp2::unimplemented(0x27b0fc0);
}

// Linux XP2 RVA 0x27af6c0
const char* IUnitGreatPerson::GetTypeName() { return "CacheUnitGreatPerson"; }

// Linux XP2 RVA 0x27b0ab0
void IUnitGreatPerson::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
