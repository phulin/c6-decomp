#include "GameCore/Cache/Lua/XP2/ICityBuildQueue.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x280fad0
void ICityBuildQueue::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<ICityBuildQueue>();
}

// Linux XP2 RVA 0x280fb40
void ICityBuildQueue::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::ICityBuildQueue::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetUnitResourceCost, 0, "lGetUnitResourceCost", 0);
    lua_setfield(L, t, "GetUnitResourceCost");
}

} // namespace GameCore::Cache::Lua::XP2
