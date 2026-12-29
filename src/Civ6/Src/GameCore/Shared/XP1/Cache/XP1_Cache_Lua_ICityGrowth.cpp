#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_ICityGrowth.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityGrowth.h"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280ddd0
void ICityGrowth::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP1\Cache\XP1_Cache_Lua_ICityGrowth.cpp)", "Shared/XP1/Cache/XP1_Cache_Lua_ICityGrowth.cpp"),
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
