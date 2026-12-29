#pragma once

#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderConfigurationManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void IWorldBuilderConfigurationManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IWorldBuilderConfigurationManager::GetTypeName() { return "WorldBuilderConfigurationManager"; }
}
