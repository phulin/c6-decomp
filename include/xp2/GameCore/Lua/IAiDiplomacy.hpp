#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IAiDiplomacy : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic">> {
public:
    // XP2 declaration 0x2c9f3e0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2c9f500
    // DWARF: static int32 lGetDiplomaticModifiers(lua_State * L);
    static int32_t lGetDiplomaticModifiers(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2c9f640
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2c9f650
    // DWARF: static int32 lAdjustBaseDiplomacy(lua_State * L);
    static int32_t lAdjustBaseDiplomacy(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2c9f660
    // DWARF: static int32 lGetDiplomaticScore(lua_State * L);
    static int32_t lGetDiplomaticScore(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2c9f670
    // DWARF: static int32 lGetDiplomaticState(lua_State * L);
    static int32_t lGetDiplomaticState(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2c9f680
    // DWARF: static int32 lGetTradeWithHuman(lua_State * L);
    static int32_t lGetTradeWithHuman(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2c9f690
    // DWARF: static int32 lSetTradeWithHuman(lua_State * L);
    static int32_t lSetTradeWithHuman(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2c9f9a0
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
