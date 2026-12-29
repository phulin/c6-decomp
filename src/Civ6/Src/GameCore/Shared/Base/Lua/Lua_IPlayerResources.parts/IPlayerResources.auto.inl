#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerResources.h"
namespace GameCore::Lua {
inline const char * IPlayerResources::GetTypeName() { return "PlayerResources"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void IPlayerResources::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
