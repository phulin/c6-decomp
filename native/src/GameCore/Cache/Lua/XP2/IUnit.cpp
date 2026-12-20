#include "GameCore/Cache/Lua/XP2/IUnit.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2814590
void IUnit::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IUnit>();
}

// Linux XP2 RVA 0x2814600
void IUnit::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IUnit::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetRockBand, 0, "lGetRockBand", 0);
    lua_setfield(L, t, "GetRockBand");
    hks_pushnamedcclosure(L, lGetUpgradeResourceCost, 0, "lGetUpgradeResourceCost", 0);
    lua_setfield(L, t, "GetUpgradeResourceCost");
}

} // namespace GameCore::Cache::Lua::XP2
