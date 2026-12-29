#pragma once

#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderMapManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline const char * IWorldBuilderMapManager::GetTypeName() { return "WorldBuilderMapManager"; }
}
namespace GameCore::Lua {
inline void IWorldBuilderMapManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
