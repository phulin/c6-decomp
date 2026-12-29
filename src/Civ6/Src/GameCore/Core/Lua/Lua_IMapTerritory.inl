#pragma once

#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapTerritory.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline const char * IMapTerritory::GetTypeName() { return "Territory"; }
}
namespace GameCore::Lua {
inline void IMapTerritory::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
