#pragma once
#include "GameCore/Lua/IBarbarianTribes.hpp"
namespace GameCore::Lua {
inline const char * IBarbarianTribes::GetTypeName() { return "IBarbarianTribes"; }
}
#include "lua_State.hpp"
#include "GameCore/Barbarian/Manager.hpp"
namespace GameCore::Lua {
inline void IBarbarianTribes::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IBarbarianTribes::lCreateTribeUnits(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Barbarian::Manager::CreateTribeUnits);
}
}
namespace GameCore::Lua {
inline int32 IBarbarianTribes::lStartOperationWithCityTarget(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Barbarian::Manager::StartOperationWithCityTarget);
}
}
namespace GameCore::Lua {
inline int32 IBarbarianTribes::lCreateTribeOfType(lua_State* L) {
    return BasicLuaMethod(L, &Barbarian::Manager::CreateTribeOfType);
}
}
namespace GameCore::Lua {
inline int32 IBarbarianTribes::lCreateSpecificTribe(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Barbarian::Manager::CreateSpecificTribe);
}
}
