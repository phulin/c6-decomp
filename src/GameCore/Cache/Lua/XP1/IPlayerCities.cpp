#include "GameCore/Cache/Lua/XP1/IPlayerCities.hpp"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280f070
void IPlayerCities::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerCities>();
}

// Linux XP2 RVA 0x280f0e0
void IPlayerCities::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerCities::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "GetNextRebelledCity", lGetNextRebelledCity);
}

// XP2 pending 0x280f120
int32_t IPlayerCities::lGetNextRebelledCity(lua_State * L) {
    /* XP2 assembly
    0x280f120: push   rbx
    0x280f121: mov    rbx,rdi
    0x280f124: mov    esi,0x1
    0x280f129: mov    edx,0x1
    0x280f12e: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x280f133: mov    rdi,rax
    0x280f136: call   1ed2010 <GameCore::Cache::Player::Cities::GetNextRebelledCity() const@plt>
    0x280f13b: mov    rdi,rbx
    0x280f13e: mov    rsi,rax
    0x280f141: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x280f146: mov    eax,0x1
    0x280f14b: pop    rbx
    0x280f14c: ret
    */
    xp2::unimplemented(0x280f120);
}

// Linux XP2 RVA 0x280f150
IPlayerCities::IPlayerCities() = default;

} // namespace GameCore::Cache::Lua::XP1
