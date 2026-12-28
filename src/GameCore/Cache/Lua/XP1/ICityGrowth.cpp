#include "GameCore/Cache/Lua/XP1/ICityGrowth.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/XP1/ICityGrowth.cpp.h"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280ddd0
void ICityGrowth::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_ICityGrowth.cpp",
            20, 51, 0) ICityGrowth());
    }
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

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280dee0
int32 ICityGrowth::lGetAmenitiesFromGovernors(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Growth::GetAmenitiesFromGovernors);
}

// Linux XP2 RVA 0x280ded0
int32 ICityGrowth::lGetLoyaltyGrowthModifier(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Growth::GetLoyaltyGrowthModifier);
}

} // namespace GameCore::Cache::Lua::XP1
