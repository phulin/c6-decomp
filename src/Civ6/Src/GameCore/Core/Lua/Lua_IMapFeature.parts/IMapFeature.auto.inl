#pragma once
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapFeature.h"
namespace GameCore::Lua {
inline const char * IMapFeature::GetTypeName() { return "MapFeature"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void IMapFeature::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
