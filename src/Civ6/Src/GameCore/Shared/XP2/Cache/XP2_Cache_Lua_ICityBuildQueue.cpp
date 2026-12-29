#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_ICityBuildQueue.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/XP2/ICityBuildQueue.cpp.h"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x280fad0
void ICityBuildQueue::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP2_CACHE("XP2_Cache_Lua_ICityBuildQueue.cpp"),
            21, 51, 0) ICityBuildQueue());
    }
}

// Linux XP2 RVA 0x280fb40
void ICityBuildQueue::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::ICityBuildQueue::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetUnitResourceCost, 0, "lGetUnitResourceCost", 0);
    lua_setfield(L, t, "GetUnitResourceCost");
}

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x280fb80
int32 ICityBuildQueue::lGetUnitResourceCost(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetUnitResourceCost(static_cast<GameCore::UnitTypes>(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)), static_cast<GameCore::MilitaryFormationTypes>(GameCore::Cache::Lua::Utility::GetTypeHash(L, 3))));
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
