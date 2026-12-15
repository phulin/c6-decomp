#include "GameCore/Cache/Lua/IUnitExperience.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b04f0
void IUnitExperience::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IUnitExperience>();
}

// Linux XP2 RVA 0x27b0570
void IUnitExperience::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetUnit", lGetUnit);
    GameCore::Lua::detail::setMethod(L, t, "GetExperiencePoints", lGetExperiencePoints);
    GameCore::Lua::detail::setMethod(L, t, "GetExperienceForNextLevel", lGetExperienceForNextLevel);
    GameCore::Lua::detail::setMethod(L, t, "GetLevel", lGetLevel);
    GameCore::Lua::detail::setMethod(L, t, "HasPromotion", lHasPromotion);
    GameCore::Lua::detail::setMethod(L, t, "GetPromotions", lGetPromotions);
    GameCore::Lua::detail::setMethod(L, t, "GetVeteranName", lGetVeteranName);
}

// XP2 pending 0x27b06c0
int32_t IUnitExperience::lGetUnit(lua_State * L) {
    /* XP2 assembly
    0x27b06c0: push   rbx
    0x27b06c1: mov    rbx,rdi
    0x27b06c4: mov    esi,0x1
    0x27b06c9: mov    edx,0x1
    0x27b06ce: call   1e4a750 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x27b06d3: mov    rdi,rax
    0x27b06d6: call   1e01ee0 <GameCore::Cache::Unit::Experience::GetUnit() const@plt>
    0x27b06db: mov    rdi,rbx
    0x27b06de: mov    rsi,rax
    0x27b06e1: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27b06e6: mov    eax,0x1
    0x27b06eb: pop    rbx
    0x27b06ec: ret
    */
    xp2::unimplemented(0x27b06c0);
}

// XP2 pending 0x27b06f0
int32_t IUnitExperience::lGetExperiencePoints(lua_State * L) {
    /* XP2 assembly
    0x27b06f0: push   rbx
    0x27b06f1: mov    rbx,rdi
    0x27b06f4: mov    esi,0x1
    0x27b06f9: mov    edx,0x1
    0x27b06fe: call   1e4a750 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0703: mov    rdi,rax
    0x27b0706: call   1f15740 <GameCore::Cache::Unit::Experience::GetExperiencePoints() const@plt>
    0x27b070b: mov    rdi,rbx
    0x27b070e: mov    esi,eax
    0x27b0710: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b0715: mov    eax,0x1
    0x27b071a: pop    rbx
    0x27b071b: ret
    */
    xp2::unimplemented(0x27b06f0);
}

// XP2 pending 0x27b0720
int32_t IUnitExperience::lGetExperienceForNextLevel(lua_State * L) {
    /* XP2 assembly
    0x27b0720: push   rbx
    0x27b0721: mov    rbx,rdi
    0x27b0724: mov    esi,0x1
    0x27b0729: mov    edx,0x1
    0x27b072e: call   1e4a750 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0733: mov    rdi,rax
    0x27b0736: call   1f80080 <GameCore::Cache::Unit::Experience::GetExperienceForNextLevel() const@plt>
    0x27b073b: mov    rdi,rbx
    0x27b073e: mov    esi,eax
    0x27b0740: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b0745: mov    eax,0x1
    0x27b074a: pop    rbx
    0x27b074b: ret
    */
    xp2::unimplemented(0x27b0720);
}

// XP2 pending 0x27b0750
int32_t IUnitExperience::lGetLevel(lua_State * L) {
    /* XP2 assembly
    0x27b0750: push   rbx
    0x27b0751: mov    rbx,rdi
    0x27b0754: mov    esi,0x1
    0x27b0759: mov    edx,0x1
    0x27b075e: call   1e4a750 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0763: mov    rdi,rax
    0x27b0766: call   1e46870 <GameCore::Cache::Unit::Experience::GetLevel() const@plt>
    0x27b076b: mov    rdi,rbx
    0x27b076e: mov    esi,eax
    0x27b0770: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b0775: mov    eax,0x1
    0x27b077a: pop    rbx
    0x27b077b: ret
    */
    xp2::unimplemented(0x27b0750);
}

// XP2 pending 0x27b0780
int32_t IUnitExperience::lHasPromotion(lua_State * L) {
    /* XP2 assembly
    0x27b0780: push   r14
    0x27b0782: push   rbx
    0x27b0783: push   rax
    0x27b0784: mov    rbx,rdi
    0x27b0787: mov    esi,0x1
    0x27b078c: mov    edx,0x1
    0x27b0791: call   1e4a750 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0796: mov    r14,rax
    0x27b0799: mov    esi,0x2
    0x27b079e: mov    rdi,rbx
    0x27b07a1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b07a6: mov    rdi,r14
    0x27b07a9: mov    esi,eax
    0x27b07ab: call   1e97d90 <GameCore::Cache::Unit::Experience::HasPromotion(GameCore::UnitPromotionTypes) const@plt>
    0x27b07b0: movzx  esi,al
    0x27b07b3: mov    rdi,rbx
    0x27b07b6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27b07bb: mov    eax,0x1
    0x27b07c0: add    rsp,0x8
    0x27b07c4: pop    rbx
    0x27b07c5: pop    r14
    0x27b07c7: ret
    */
    xp2::unimplemented(0x27b0780);
}

// XP2 pending 0x27b07d0
int32_t IUnitExperience::lGetPromotions(lua_State * L) {
    /* XP2 assembly
    0x27b07d0: push   rbp
    0x27b07d1: push   r15
    0x27b07d3: push   r14
    0x27b07d5: push   rbx
    0x27b07d6: sub    rsp,0x18
    0x27b07da: mov    r14,rdi
    0x27b07dd: mov    esi,0x1
    0x27b07e2: mov    edx,0x1
    0x27b07e7: call   1e4a750 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x27b07ec: mov    rbx,rax
    0x27b07ef: mov    rbp,rsp
    0x27b07f2: mov    rdi,rbp
    0x27b07f5: call   1eef2a0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b07fa: mov    rdi,rbx
    0x27b07fd: mov    rsi,rbp
    0x27b0800: call   1faeb30 <GameCore::Cache::Unit::Experience::GetPromotions(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27b0805: mov    rdi,rsp
    0x27b0808: call   1e67270 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b080d: xor    edx,edx
    0x27b080f: mov    rdi,r14
    0x27b0812: mov    esi,eax
    0x27b0814: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b0819: mov    rbp,rsp
    0x27b081c: mov    rdi,rbp
    0x27b081f: call   1e405d0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27b0824: mov    rbx,rax
    0x27b0827: mov    rdi,rbp
    0x27b082a: call   1edb530 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27b082f: mov    r15,rax
    0x27b0832: cmp    rbx,r15
    0x27b0835: je     27b0865
    0x27b0837: mov    ebp,0x1
    0x27b083c: nop    DWORD PTR [rax+0x0]
    0x27b0840: mov    esi,DWORD PTR [rbx]
    0x27b0842: mov    rdi,r14
    0x27b0845: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b084a: mov    esi,0xfffffffe
    0x27b084f: mov    rdi,r14
    0x27b0852: mov    edx,ebp
    0x27b0854: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b0859: add    ebp,0x1
    0x27b085c: add    rbx,0x4
    0x27b0860: cmp    r15,rbx
    0x27b0863: jne    27b0840
    0x27b0865: mov    rdi,rsp
    0x27b0868: call   1eb7f90 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b086d: mov    eax,0x1
    0x27b0872: add    rsp,0x18
    0x27b0876: pop    rbx
    0x27b0877: pop    r14
    0x27b0879: pop    r15
    0x27b087b: pop    rbp
    0x27b087c: ret
    0x27b087d: jmp    27b087f
    0x27b087f: mov    rbx,rax
    0x27b0882: mov    rdi,rsp
    0x27b0885: call   1eb7f90 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b088a: mov    rdi,rbx
    0x27b088d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27b07d0);
}

// XP2 pending 0x27b08a0
int32_t IUnitExperience::lGetVeteranName(lua_State * L) {
    /* XP2 assembly
    0x27b08a0: push   rbx
    0x27b08a1: mov    rbx,rdi
    0x27b08a4: mov    esi,0x1
    0x27b08a9: mov    edx,0x1
    0x27b08ae: call   1e4a750 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x27b08b3: mov    rdi,rax
    0x27b08b6: call   1e9c2e0 <GameCore::Cache::Unit::Experience::GetVeteranName() const@plt>
    0x27b08bb: mov    rdi,rbx
    0x27b08be: mov    rsi,rax
    0x27b08c1: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27b08c6: mov    eax,0x1
    0x27b08cb: pop    rbx
    0x27b08cc: ret
    */
    xp2::unimplemented(0x27b08a0);
}

// Linux XP2 RVA 0x27b08d0
IUnitExperience::IUnitExperience() = default;

// Linux XP2 RVA 0x27af6a0
const char* IUnitExperience::GetTypeName() { return "CacheUnitExperience"; }

// Linux XP2 RVA 0x27b0560
void IUnitExperience::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
