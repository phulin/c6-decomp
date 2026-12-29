#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityBuildQueue.h"
namespace GameCore::Lua {
inline const char * ICityBuildQueue::GetTypeName() { return "CityBuildQueue"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void ICityBuildQueue::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
