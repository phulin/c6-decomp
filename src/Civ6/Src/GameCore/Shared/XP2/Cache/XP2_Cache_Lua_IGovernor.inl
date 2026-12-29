#pragma once

#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IGovernor.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"
namespace GameCore::Cache::Lua::XP2 {
inline int32 IGovernor::lCanAssignToMajorCiv(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::CanAssignToMajorCiv);
}
}
