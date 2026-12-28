#pragma once
#include "GameCore/Lua/IWorldBuilderManager.hpp"
#include "auto/GameCore/WorldBuilder/Manager.inl"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline WorldBuilder::Manager* IWorldBuilderManager::GetInstance(lua_State*, int) {
    return &WorldBuilder::Manager::GetInstance();
}
}
namespace GameCore::Lua {
inline const char * IWorldBuilderManager::GetInstanceName() { return "WorldBuilder"; }
}
namespace GameCore::Lua {
inline int32 IWorldBuilderManager::lIsActive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::WorldBuilder::Manager::IsActive);
}
}
namespace GameCore::Lua {
inline int32 IWorldBuilderManager::lIsMod(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::WorldBuilder::Manager::IsMod);
}
}
namespace GameCore::Lua {
inline int32 IWorldBuilderManager::lSetMod(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::WorldBuilder::Manager::SetMod);
}
}
