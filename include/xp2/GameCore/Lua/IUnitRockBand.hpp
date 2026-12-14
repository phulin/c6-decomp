#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IUnitRockBand : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand">> {
public:
    // XP2 declaration 0x2ce65a0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x2ce6660
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce6670
    // DWARF: static int32 lGetLevel(lua_State * L);
    static int32_t lGetLevel(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6680
    // DWARF: static int32 lGetAlbumSales(lua_State * L);
    static int32_t lGetAlbumSales(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce6690
    // DWARF: static int32 lIsMaxLevel(lua_State * L);
    static int32_t lIsMaxLevel(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce66a0
    // DWARF: static int32 lIsMaxPromotions(lua_State * L);
    static int32_t lIsMaxPromotions(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce67f0
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
