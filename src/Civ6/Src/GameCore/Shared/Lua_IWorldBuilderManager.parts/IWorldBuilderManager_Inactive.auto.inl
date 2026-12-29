#pragma once
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderManager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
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
