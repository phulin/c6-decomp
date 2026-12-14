#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/IPlayerDiplomacy.hpp"

namespace GameCore::Lua::XP2 {

class IPlayerDiplomacy : public GameCore::Lua::IPlayerDiplomacy {
public:
    // XP2 declaration 0x2ceb6e0
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceb750
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ceb820
    static int32_t lGetFavor(lua_State * L);
    // XP2 declaration 0x2ceb870
    static int32_t lChangeFavor(lua_State * L);
    // XP2 declaration 0x2ceb8d0
    static int32_t lGetFavorPerTurn(lua_State * L);
public:
    // XP2 declaration 0x2ceb970
    IPlayerDiplomacy();
protected:
    // XP2 declaration 0x2ceb990
    static int32_t lCalcFavorPerTurnFromAlliances(lua_State * L);
};

} // namespace GameCore::Lua::XP2
