#pragma once

#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderPlayerManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline const char * IWorldBuilderPlayerManager::GetTypeName() { return "WorldBuilderPlayerManager"; }
}
namespace GameCore::Lua {
inline void IWorldBuilderPlayerManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
