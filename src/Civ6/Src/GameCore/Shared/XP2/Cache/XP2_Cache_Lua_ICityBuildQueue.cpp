#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_ICityBuildQueue.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityBuildQueue.h"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x280fad0
void ICityBuildQueue::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP2\Cache\XP2_Cache_Lua_ICityBuildQueue.cpp)", "Shared/XP2/Cache/XP2_Cache_Lua_ICityBuildQueue.cpp"),
            21, 51, 0) ICityBuildQueue());
    }
}

// Linux XP2 RVA 0x280fb40
void ICityBuildQueue::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::ICityBuildQueue::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetUnitResourceCost, 0, "lGetUnitResourceCost", 0);
    lua_setfield(L, t, "GetUnitResourceCost");
}

// Linux XP2 RVA 0x280fb80
int32 ICityBuildQueue::lGetUnitResourceCost(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto unitType = GameCore::Cache::Lua::Utility::GetTypeHash(L, 2);
    const auto formationType = GameCore::Cache::Lua::Utility::GetTypeHash(L, 3);
    lua_pushinteger(L, instance->GetUnitResourceCost(static_cast<GameCore::UnitTypes>(unitType), static_cast<GameCore::MilitaryFormationTypes>(formationType)));
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
