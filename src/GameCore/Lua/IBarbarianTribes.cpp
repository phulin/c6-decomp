#include "GameCore/Lua/IBarbarianTribes.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IBarbarianTribes.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca08b0
void IBarbarianTribes::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca07f0
void IBarbarianTribes::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lCreateTribeOfType, 0, "lCreateTribeOfType", 0);
    lua_setfield(L, t, "CreateTribeOfType");
    hks_pushnamedcclosure(L, lCreateSpecificTribe, 0, "lCreateSpecificTribe", 0);
    lua_setfield(L, t, "CreateSpecificTribe");
    hks_pushnamedcclosure(L, lCreateTribeUnits, 0, "lCreateTribeUnits", 0);
    lua_setfield(L, t, "CreateTribeUnits");
    hks_pushnamedcclosure(L, lStartOperationWithCityTarget, 0, "lStartOperationWithCityTarget", 0);
    lua_setfield(L, t, "StartOperationWithCityTarget");
}

// Linux XP2 RVA 0x2ca08e0
int32 IBarbarianTribes::lCreateTribeUnits(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Barbarian::Manager::CreateTribeUnits);
}

// Linux XP2 RVA 0x2ca08f0
int32 IBarbarianTribes::lStartOperationWithCityTarget(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Barbarian::Manager::StartOperationWithCityTarget);
}

// Linux XP2 RVA 0x2ca08c0
int32 IBarbarianTribes::lCreateTribeOfType(lua_State* L) {
    return BasicLuaMethod(L, &Barbarian::Manager::CreateTribeOfType);
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca08d0
int32 IBarbarianTribes::lCreateSpecificTribe(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Barbarian::Manager::CreateSpecificTribe);
}

} // namespace GameCore::Lua
