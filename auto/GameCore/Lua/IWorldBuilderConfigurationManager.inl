#pragma once
#include "GameCore/Lua/IWorldBuilderConfigurationManager.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline void IWorldBuilderConfigurationManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IWorldBuilderConfigurationManager::GetTypeName() { return "WorldBuilderConfigurationManager"; }
}
