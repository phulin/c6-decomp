#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IGovernor.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGovernor.inl"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IGovernor.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2812f70
void IGovernor::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP2_CACHE("XP2_Cache_Lua_IGovernor.cpp"),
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
