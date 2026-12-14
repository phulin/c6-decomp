#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class ICityGold : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold> {
public:
    // Linux XP2 RVA 0x2773e60
    static const char* GetTypeName() { return "CacheCityGold"; }
    // XP2 declaration 0x277abe0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x277ac50
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x277ac60
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x277ad50
    static int32_t lGetPurchaseCost(lua_State * L);
    // XP2 declaration 0x277ade0
    static int32_t lGetPlotPurchaseCost(lua_State * L);
    // XP2 declaration 0x277ae70
    static int32_t lCanPlaceUnit(lua_State * L);
    // XP2 declaration 0x277aec0
    static int32_t lIsBuildingFaithPurchaseEnabled(lua_State * L);
    // XP2 declaration 0x277af10
    static int32_t lIsUnitFaithPurchaseEnabled(lua_State * L);
public:
    // XP2 declaration 0x277af60
    ICityGold();
};

} // namespace GameCore::Cache::Lua
