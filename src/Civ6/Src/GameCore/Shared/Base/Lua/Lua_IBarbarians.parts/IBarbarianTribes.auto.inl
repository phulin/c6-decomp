#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IBarbarians.h"
namespace GameCore::Lua {
inline const char * IBarbarianTribes::GetTypeName() { return "IBarbarianTribes"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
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
