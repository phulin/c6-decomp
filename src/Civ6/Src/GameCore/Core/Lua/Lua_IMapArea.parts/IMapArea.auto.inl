#pragma once
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapArea.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void IMapArea::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IMapArea::GetTypeName() { return "Area"; }
}
