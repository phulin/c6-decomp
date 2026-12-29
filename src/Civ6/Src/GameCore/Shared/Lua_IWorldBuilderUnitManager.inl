#pragma once

#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderUnitManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline const char * IWorldBuilderUnitManager::GetTypeName() { return "WorldBuilderUnitManager"; }
}
namespace GameCore::Lua {
inline void IWorldBuilderUnitManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
