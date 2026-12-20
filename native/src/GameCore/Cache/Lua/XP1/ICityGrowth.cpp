#include "GameCore/Cache/Lua/XP1/ICityGrowth.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280ddd0
void ICityGrowth::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<ICityGrowth>();
}

// Linux XP2 RVA 0x280de40
void ICityGrowth::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::ICityGrowth::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetLoyaltyGrowthModifier, 0, "lGetLoyaltyGrowthModifier", 0);
    lua_setfield(L, t, "GetLoyaltyGrowthModifier");
    hks_pushnamedcclosure(L, lGetAmenitiesFromGovernors, 0, "lGetAmenitiesFromGovernors", 0);
    lua_setfield(L, t, "GetAmenitiesFromGovernors");
}

} // namespace GameCore::Cache::Lua::XP1
