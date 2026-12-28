#pragma once
#include "GameCore/Lua/IWorldBuilderUnitManager.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline const char * IWorldBuilderUnitManager::GetTypeName() { return "WorldBuilderUnitManager"; }
}
namespace GameCore::Lua {
inline void IWorldBuilderUnitManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
