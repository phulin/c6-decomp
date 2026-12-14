#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class ICityGold : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold">> {
public:
    // XP2 declaration 0x2773e60
    static const char * GetTypeName();
    // XP2 declaration 0x277abe0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277ac50
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277ac60
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x277ad50
    // DWARF: static int32 lGetPurchaseCost(lua_State * L);
    static int32_t lGetPurchaseCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277ade0
    // DWARF: static int32 lGetPlotPurchaseCost(lua_State * L);
    static int32_t lGetPlotPurchaseCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277ae70
    // DWARF: static int32 lCanPlaceUnit(lua_State * L);
    static int32_t lCanPlaceUnit(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277aec0
    // DWARF: static int32 lIsBuildingFaithPurchaseEnabled(lua_State * L);
    static int32_t lIsBuildingFaithPurchaseEnabled(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277af10
    // DWARF: static int32 lIsUnitFaithPurchaseEnabled(lua_State * L);
    static int32_t lIsUnitFaithPurchaseEnabled(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x277af60
    ICityGold();
};

} // namespace xp2::GameCore::Cache::Lua
