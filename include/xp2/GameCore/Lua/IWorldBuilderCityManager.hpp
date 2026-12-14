#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IWorldBuilderCityManager : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager">> {
public:
    // XP2 declaration 0x2d3ecd0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2d3ef70
    // DWARF: static int32 lGetCity(lua_State * L);
    static int32_t lGetCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3f000
    // DWARF: static int32 lCreate(lua_State * L);
    static int32_t lCreate(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3f0d0
    // DWARF: static int32 lRemove(lua_State * L);
    static int32_t lRemove(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3f140
    // DWARF: static int32 lRemoveAt(lua_State * L);
    static int32_t lRemoveAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3f1c0
    // DWARF: static int32 lRemoveAll(lua_State * L);
    static int32_t lRemoveAll(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3f210
    // DWARF: static int32 lSetPlotOwner(lua_State * L);
    static int32_t lSetPlotOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3f2d0
    // DWARF: static int32 lGetPlotOwner(lua_State * L);
    static int32_t lGetPlotOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3f3f0
    // DWARF: static int32 lCreateBuilding(lua_State * L);
    static int32_t lCreateBuilding(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3f4e0
    // DWARF: static int32 lRemoveBuilding(lua_State * L);
    static int32_t lRemoveBuilding(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3f570
    // DWARF: static int32 lCreateDistrict(lua_State * L);
    static int32_t lCreateDistrict(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3f660
    // DWARF: static int32 lRemoveDistrict(lua_State * L);
    static int32_t lRemoveDistrict(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3f720
    // DWARF: static int32 lGetCityValue(lua_State * L);
    static int32_t lGetCityValue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3f820
    // DWARF: static int32 lSetCityValue(lua_State * L);
    static int32_t lSetCityValue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3f930
    // DWARF: static int32 lGetDistrictValue(lua_State * L);
    static int32_t lGetDistrictValue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d3fa20
    // DWARF: static int32 lSetDistrictValue(lua_State * L);
    static int32_t lSetDistrictValue(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2d3fb70
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
private:
    // XP2 declaration 0x2d3fb80
    // DWARF: static void PushRequirementsResults(lua_State * L, GameCore::Requirements::Results * pResults);
    static void PushRequirementsResults(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::Requirements::Results"> * pResults);
public:
    // XP2 declaration 0x2d40390
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
