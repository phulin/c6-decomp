#include "GameCore/Cache/Governor/Instance.hpp"
#include "GameCore/Cache/Lua/XP2/IGovernor.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2812f70
void IGovernor::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IGovernor.cpp",
            18, 51, 0) IGovernor());
    }
}

// Linux XP2 RVA 0x2812fe0
void IGovernor::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IGovernor::PushMethods(L, t);
    hks_pushnamedcclosure(L, lCanAssignToMajorCiv, 0, "lCanAssignToMajorCiv", 0);
    lua_setfield(L, t, "CanAssignToMajorCiv");
}

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813040
int32 IGovernor::lCanAssignToMajorCiv(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::CanAssignToMajorCiv);
}

} // namespace GameCore::Cache::Lua::XP2
