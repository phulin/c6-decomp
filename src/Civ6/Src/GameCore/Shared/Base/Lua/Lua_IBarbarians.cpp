#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IBarbarians.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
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
