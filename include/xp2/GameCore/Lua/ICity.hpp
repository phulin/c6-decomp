#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class ICity : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Lua::ICity, GameCore::City::Instance">> {
public:
    // XP2 declaration 0x2ca12e0
    static const char * GetTypeName();
    // XP2 declaration 0x2ca13f0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1460
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1470
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2ca1930
    // DWARF: static int32 lGetID(lua_State * L);
    static int32_t lGetID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1970
    // DWARF: static int32 lGetX(lua_State * L);
    static int32_t lGetX(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca19b0
    // DWARF: static int32 lGetY(lua_State * L);
    static int32_t lGetY(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca19f0
    // DWARF: static int32 lGetLocation(lua_State * L);
    static int32_t lGetLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1a20
    // DWARF: static int32 lGetPlot(lua_State * L);
    static int32_t lGetPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1a60
    // DWARF: static int32 lGetOwner(lua_State * L);
    static int32_t lGetOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1aa0
    // DWARF: static int32 lGetOriginalOwner(lua_State * L);
    static int32_t lGetOriginalOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1ae0
    // DWARF: static int32 lGetName(lua_State * L);
    static int32_t lGetName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1b30
    // DWARF: static int32 lGetBuildings(lua_State * L);
    static int32_t lGetBuildings(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1b60
    // DWARF: static int32 lGetCitizens(lua_State * L);
    static int32_t lGetCitizens(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1b90
    // DWARF: static int32 lGetGrowth(lua_State * L);
    static int32_t lGetGrowth(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1bc0
    // DWARF: static int32 lGetBuildQueue(lua_State * L);
    static int32_t lGetBuildQueue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1bf0
    // DWARF: static int32 lGetDistricts(lua_State * L);
    static int32_t lGetDistricts(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1c20
    // DWARF: static int32 lGetReligion(lua_State * L);
    static int32_t lGetReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1c50
    // DWARF: static int32 lGetOwnedPlots(lua_State * L);
    static int32_t lGetOwnedPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1d30
    // DWARF: static int32 lGetBuildingFaithPurchaseEnabled(lua_State * L);
    static int32_t lGetBuildingFaithPurchaseEnabled(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1d80
    // DWARF: static int32 lSetBuildingFaithPurchaseEnabled(lua_State * L);
    static int32_t lSetBuildingFaithPurchaseEnabled(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1de0
    // DWARF: static int32 lGetUnitFaithPurchaseEnabled(lua_State * L);
    static int32_t lGetUnitFaithPurchaseEnabled(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1e30
    // DWARF: static int32 lSetUnitFaithPurchaseEnabled(lua_State * L);
    static int32_t lSetUnitFaithPurchaseEnabled(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1e90
    // DWARF: static int32 lGetYield(lua_State * L);
    static int32_t lGetYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1ef0
    // DWARF: static int32 lGetProperty(lua_State * L);
    static int32_t lGetProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1f20
    // DWARF: static int32 lSetProperty(lua_State * L);
    static int32_t lSetProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1fa0
    // DWARF: static int32 lGetProperties(lua_State * L);
    static int32_t lGetProperties(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca1ff0
    // DWARF: static int32 lAttachModifierByID(lua_State * L);
    static int32_t lAttachModifierByID(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca2130
    ICity();
protected:
    // XP2 declaration 0x2ca2150
    // DWARF: static int32 lGetPopulation(lua_State * L);
    static int32_t lGetPopulation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca2160
    // DWARF: static int32 lChangePopulation(lua_State * L);
    static int32_t lChangePopulation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca2170
    // DWARF: static int32 lSetName(lua_State * L);
    static int32_t lSetName(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
