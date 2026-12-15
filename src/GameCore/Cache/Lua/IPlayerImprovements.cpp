#include "GameCore/Cache/Lua/IPlayerImprovements.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a4e70
void IPlayerImprovements::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerImprovements>();
}

// Linux XP2 RVA 0x27a4ef0
void IPlayerImprovements::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetImprovementPlots", lGetImprovementPlots);
}

// XP2 pending 0x27a4f30
int32_t IPlayerImprovements::lGetImprovementPlots(lua_State * L) {
    /* XP2 assembly
    0x27a4f30: push   rbp
    0x27a4f31: push   r15
    0x27a4f33: push   r14
    0x27a4f35: push   rbx
    0x27a4f36: sub    rsp,0x18
    0x27a4f3a: mov    r14,rdi
    0x27a4f3d: mov    esi,0x1
    0x27a4f42: mov    edx,0x1
    0x27a4f47: call   1eabd80 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>::GetInstance(lua_State*, int, bool)@plt>
    0x27a4f4c: mov    rbx,rax
    0x27a4f4f: test   rbx,rbx
    0x27a4f52: je     27a4fdd
    0x27a4f58: mov    rbp,rsp
    0x27a4f5b: mov    rdi,rbp
    0x27a4f5e: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27a4f63: mov    rdi,rbx
    0x27a4f66: mov    rsi,rbp
    0x27a4f69: call   1e5fd20 <GameCore::Cache::Player::Improvements::GetImprovementPlots(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27a4f6e: mov    rdi,rsp
    0x27a4f71: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a4f76: xor    edx,edx
    0x27a4f78: mov    rdi,r14
    0x27a4f7b: mov    esi,eax
    0x27a4f7d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a4f82: mov    rbp,rsp
    0x27a4f85: mov    rdi,rbp
    0x27a4f88: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27a4f8d: mov    rbx,rax
    0x27a4f90: mov    rdi,rbp
    0x27a4f93: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27a4f98: mov    r15,rax
    0x27a4f9b: cmp    rbx,r15
    0x27a4f9e: je     27a4fd5
    0x27a4fa0: mov    ebp,0x1
    0x27a4fa5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27a4fb0: mov    esi,DWORD PTR [rbx]
    0x27a4fb2: mov    rdi,r14
    0x27a4fb5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a4fba: mov    esi,0xfffffffe
    0x27a4fbf: mov    rdi,r14
    0x27a4fc2: mov    edx,ebp
    0x27a4fc4: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a4fc9: add    ebp,0x1
    0x27a4fcc: add    rbx,0x4
    0x27a4fd0: cmp    r15,rbx
    0x27a4fd3: jne    27a4fb0
    0x27a4fd5: mov    rdi,rsp
    0x27a4fd8: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a4fdd: mov    eax,0x1
    0x27a4fe2: add    rsp,0x18
    0x27a4fe6: pop    rbx
    0x27a4fe7: pop    r14
    0x27a4fe9: pop    r15
    0x27a4feb: pop    rbp
    0x27a4fec: ret
    0x27a4fed: jmp    27a4fef
    0x27a4fef: mov    rbx,rax
    0x27a4ff2: mov    rdi,rsp
    0x27a4ff5: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a4ffa: mov    rdi,rbx
    0x27a4ffd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27a4f30);
}

// Linux XP2 RVA 0x27a5010
IPlayerImprovements::IPlayerImprovements() = default;

// Linux XP2 RVA 0x279e9e0
const char* IPlayerImprovements::GetTypeName() { return "CachePlayerImprovements"; }

// Linux XP2 RVA 0x27a4ee0
void IPlayerImprovements::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
