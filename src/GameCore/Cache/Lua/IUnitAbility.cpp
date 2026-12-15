#include "GameCore/Cache/Lua/IUnitAbility.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27af740
void IUnitAbility::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IUnitAbility>();
}

// Linux XP2 RVA 0x27af7c0
void IUnitAbility::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetAbilities", lGetAbilities);
}

// XP2 pending 0x27af800
int32_t IUnitAbility::lGetAbilities(lua_State * L) {
    /* XP2 assembly
    0x27af800: push   rbp
    0x27af801: push   r15
    0x27af803: push   r14
    0x27af805: push   rbx
    0x27af806: sub    rsp,0x18
    0x27af80a: mov    r14,rdi
    0x27af80d: mov    esi,0x1
    0x27af812: mov    edx,0x1
    0x27af817: call   1fa7510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>::GetInstance(lua_State*, int, bool)@plt>
    0x27af81c: mov    rbx,rax
    0x27af81f: mov    rbp,rsp
    0x27af822: mov    rdi,rbp
    0x27af825: call   1e42c60 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27af82a: mov    rdi,rbx
    0x27af82d: call   1e83fc0 <GameCore::Cache::Unit::Ability::GetAbilities() const@plt>
    0x27af832: mov    rdi,rbp
    0x27af835: mov    rsi,rax
    0x27af838: call   1eb5f10 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27af83d: mov    rdi,rsp
    0x27af840: call   1e730c0 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27af845: xor    edx,edx
    0x27af847: mov    rdi,r14
    0x27af84a: mov    esi,eax
    0x27af84c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27af851: mov    rbp,rsp
    0x27af854: mov    rdi,rbp
    0x27af857: call   1e4c110 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27af85c: mov    rbx,rax
    0x27af85f: mov    rdi,rbp
    0x27af862: call   1ee4750 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27af867: mov    r15,rax
    0x27af86a: cmp    rbx,r15
    0x27af86d: je     27af8a5
    0x27af86f: mov    ebp,0x1
    0x27af874: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27af880: mov    esi,DWORD PTR [rbx]
    0x27af882: mov    rdi,r14
    0x27af885: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27af88a: mov    esi,0xfffffffe
    0x27af88f: mov    rdi,r14
    0x27af892: mov    edx,ebp
    0x27af894: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27af899: add    ebp,0x1
    0x27af89c: add    rbx,0x4
    0x27af8a0: cmp    r15,rbx
    0x27af8a3: jne    27af880
    0x27af8a5: mov    rdi,rsp
    0x27af8a8: call   1e1e880 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27af8ad: mov    eax,0x1
    0x27af8b2: add    rsp,0x18
    0x27af8b6: pop    rbx
    0x27af8b7: pop    r14
    0x27af8b9: pop    r15
    0x27af8bb: pop    rbp
    0x27af8bc: ret
    0x27af8bd: jmp    27af8bf
    0x27af8bf: mov    rbx,rax
    0x27af8c2: mov    rdi,rsp
    0x27af8c5: call   1e1e880 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27af8ca: mov    rdi,rbx
    0x27af8cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27af800);
}

// Linux XP2 RVA 0x27af8e0
IUnitAbility::IUnitAbility() = default;

// Linux XP2 RVA 0x27af6b0
const char* IUnitAbility::GetTypeName() { return "CacheUnitAbility"; }

// Linux XP2 RVA 0x27af7b0
void IUnitAbility::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
