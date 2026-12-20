#include "GameCore/Cache/Lua/XP2/IGovernor.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2812f70
void IGovernor::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IGovernor>();
}

// Linux XP2 RVA 0x2812fe0
void IGovernor::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IGovernor::PushMethods(L, t);
    hks_pushnamedcclosure(L, lCanAssignToMajorCiv, 0, "lCanAssignToMajorCiv", 0);
    lua_setfield(L, t, "CanAssignToMajorCiv");
}

} // namespace GameCore::Cache::Lua::XP2
