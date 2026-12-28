#pragma once
#include "GameCore/Lua/IWorldBuilderManager_Inactive.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline WorldBuilder::Manager* IWorldBuilderManager_Inactive::GetInstance(lua_State*, int) {
    return &WorldBuilder::Manager::GetInstance();
}
}
namespace GameCore::Lua {
inline const char * IWorldBuilderManager_Inactive::GetInstanceName() { return "WorldBuilder"; }
}
namespace GameCore::Lua {
inline int32 IWorldBuilderManager_Inactive::lIsActive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::WorldBuilder::Manager::IsActive);
}
}
