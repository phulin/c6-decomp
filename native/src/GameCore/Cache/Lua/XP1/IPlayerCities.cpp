#include "GameCore/Cache/Lua/XP1/IPlayerCities.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280f070
void IPlayerCities::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IPlayerCities>();
}

// Linux XP2 RVA 0x280f0e0
void IPlayerCities::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerCities::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetNextRebelledCity, 0, "lGetNextRebelledCity", 0);
    lua_setfield(L, t, "GetNextRebelledCity");
}

} // namespace GameCore::Cache::Lua::XP1
