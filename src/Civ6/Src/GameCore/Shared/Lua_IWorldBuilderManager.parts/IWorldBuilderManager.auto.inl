#pragma once
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderManager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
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
