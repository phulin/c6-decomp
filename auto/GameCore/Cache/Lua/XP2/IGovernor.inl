#pragma once
#include "GameCore/Cache/Lua/XP2/IGovernor.hpp"
#include "GameCore/Cache/Governor/Instance.hpp"
namespace GameCore::Cache::Lua::XP2 {
inline int32 IGovernor::lCanAssignToMajorCiv(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::CanAssignToMajorCiv);
}
}
