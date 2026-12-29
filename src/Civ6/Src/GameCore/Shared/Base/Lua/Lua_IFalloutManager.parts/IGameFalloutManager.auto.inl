#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IFalloutManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void IGameFalloutManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IGameFalloutManager::GetTypeName() { return "GameFalloutManager"; }
}
