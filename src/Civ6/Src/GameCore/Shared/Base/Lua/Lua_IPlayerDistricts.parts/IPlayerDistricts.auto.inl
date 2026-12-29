#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerDistricts.h"
namespace GameCore::Lua {
inline const char * IPlayerDistricts::GetTypeName() { return "CachePlayerDistricts"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void IPlayerDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
