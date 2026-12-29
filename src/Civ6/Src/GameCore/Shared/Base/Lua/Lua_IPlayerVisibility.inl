#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerVisibility.h"
namespace GameCore::Lua {
inline const char * IPlayerVisibility::GetTypeName() { return "PlayerVisibility"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void IPlayerVisibility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
