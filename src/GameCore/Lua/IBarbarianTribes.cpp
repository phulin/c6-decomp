#include "GameCore/Lua/IBarbarianTribes.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IBarbarianTribes.cpp.h"

namespace GameCore::Lua {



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







} // namespace GameCore::Lua

namespace GameCore::Lua {



} // namespace GameCore::Lua
