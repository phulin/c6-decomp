#include "GameCore/Cache/Lua/XP2/IUnit.hpp"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2814590
void IUnit::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IUnit>();
}

// Linux XP2 RVA 0x2814600
void IUnit::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IUnit::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "GetRockBand", lGetRockBand);
    GameCore::Lua::detail::setMethod(L, t, "GetUpgradeResourceCost", lGetUpgradeResourceCost);
}

// XP2 pending 0x2814670
int32_t IUnit::lGetRockBand(lua_State * L) {
    /* XP2 assembly
    0x2814670: push   rbx
    0x2814671: mov    rbx,rdi
    0x2814674: mov    esi,0x1
    0x2814679: mov    edx,0x1
    0x281467e: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2814683: mov    rdi,rax
    0x2814686: call   1e57f50 <GameCore::Cache::Unit::Instance::GetRockBand() const@plt>
    0x281468b: mov    rdi,rbx
    0x281468e: mov    rsi,rax
    0x2814691: call   1f18460 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::Push(lua_State*, GameCore::Cache::Unit::RockBand*)@plt>
    0x2814696: mov    eax,0x1
    0x281469b: pop    rbx
    0x281469c: ret
    */
    xp2::unimplemented(0x2814670);
}

// XP2 pending 0x28146a0
int32_t IUnit::lGetUpgradeResourceCost(lua_State * L) {
    /* XP2 assembly
    0x28146a0: push   rbp
    0x28146a1: push   r14
    0x28146a3: push   rbx
    0x28146a4: mov    r14,rdi
    0x28146a7: mov    esi,0x1
    0x28146ac: mov    edx,0x1
    0x28146b1: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x28146b6: mov    rbx,rax
    0x28146b9: mov    rdi,rbx
    0x28146bc: call   1e979e0 <GameCore::Cache::Unit::Instance::GetUpgradeResource() const@plt>
    0x28146c1: mov    ebp,eax
    0x28146c3: mov    rdi,rbx
    0x28146c6: call   1f229b0 <GameCore::Cache::Unit::Instance::GetUpgradeResourceCost() const@plt>
    0x28146cb: mov    ebx,eax
    0x28146cd: mov    rdi,r14
    0x28146d0: mov    esi,ebp
    0x28146d2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x28146d7: mov    rdi,r14
    0x28146da: mov    esi,ebx
    0x28146dc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x28146e1: mov    eax,0x2
    0x28146e6: pop    rbx
    0x28146e7: pop    r14
    0x28146e9: pop    rbp
    0x28146ea: ret
    */
    xp2::unimplemented(0x28146a0);
}

// Linux XP2 RVA 0x28146f0
IUnit::IUnit() = default;

} // namespace GameCore::Cache::Lua::XP2
