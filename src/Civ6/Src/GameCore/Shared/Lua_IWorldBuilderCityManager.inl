#pragma once

#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderCityManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void IWorldBuilderCityManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IWorldBuilderCityManager::GetTypeName() { return "WorldBuilderCityManager"; }
}
