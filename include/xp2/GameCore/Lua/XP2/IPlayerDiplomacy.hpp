#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/IPlayerDiplomacy.hpp"

namespace xp2::GameCore::Lua::XP2 {

class IPlayerDiplomacy : public GameCore::Lua::IPlayerDiplomacy {
public:
    // XP2 declaration 0x2ceb6e0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ceb750
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2ceb820
    // DWARF: static int32 lGetFavor(lua_State * L);
    static int32_t lGetFavor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ceb870
    // DWARF: static int32 lChangeFavor(lua_State * L);
    static int32_t lChangeFavor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ceb8d0
    // DWARF: static int32 lGetFavorPerTurn(lua_State * L);
    static int32_t lGetFavorPerTurn(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ceb970
    IPlayerDiplomacy();
protected:
    // XP2 declaration 0x2ceb990
    // DWARF: static int32 lCalcFavorPerTurnFromAlliances(lua_State * L);
    static int32_t lCalcFavorPerTurnFromAlliances(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua::XP2
