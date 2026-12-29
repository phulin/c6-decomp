#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerWMDs.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline const char * IPlayerWMDs::GetTypeName() { return "PlayerWMDs"; }
}
namespace GameCore::Lua {
inline void IPlayerWMDs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
