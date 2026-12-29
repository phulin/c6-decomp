#pragma once

#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderModManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline const char * IWorldBuilderModManager::GetTypeName() { return "WorldBuilderModManager"; }
}
namespace GameCore::Lua {
inline void IWorldBuilderModManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
