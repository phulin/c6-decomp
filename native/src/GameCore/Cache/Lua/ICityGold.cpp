#include "GameCore/Cache/Lua/ICityGold.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/City/Gold.hpp"
#include "lua_State.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773e60
const char * ICityGold::GetTypeName() { return "CacheCityGold"; }

// Linux XP2 RVA 0x277ac50
void ICityGold::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x277abe0
void ICityGold::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityGold.cpp",
            27, 51, 0) ICityGold());
    }
}

// Linux XP2 RVA 0x277ac60
void ICityGold::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetPurchaseCost, 0, "lGetPurchaseCost", 0);
    lua_setfield(L, t, "GetPurchaseCost");
    hks_pushnamedcclosure(L, lGetPlotPurchaseCost, 0, "lGetPlotPurchaseCost", 0);
    lua_setfield(L, t, "GetPlotPurchaseCost");
    hks_pushnamedcclosure(L, lCanPlaceUnit, 0, "lCanPlaceUnit", 0);
    lua_setfield(L, t, "CanPlaceUnit");
    hks_pushnamedcclosure(L, lIsBuildingFaithPurchaseEnabled, 0, "lIsBuildingFaithPurchaseEnabled", 0);
    lua_setfield(L, t, "IsBuildingFaithPurchaseEnabled");
    hks_pushnamedcclosure(L, lIsUnitFaithPurchaseEnabled, 0, "lIsUnitFaithPurchaseEnabled", 0);
    lua_setfield(L, t, "IsUnitFaithPurchaseEnabled");
}

} // namespace GameCore::Cache::Lua
