#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Lua/IPlayerDiplomacy.hpp"
#include "int32.hpp"

namespace GameCore::Lua::XP2 {

class IPlayerDiplomacy : public GameCore::Lua::IPlayerDiplomacy {
public:
    // XP2 declaration 0x2ceb6e0
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceb750
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ceb820
    static int32 lGetFavor(lua_State * L);
    // XP2 declaration 0x2ceb870
    static int32 lChangeFavor(lua_State * L);
    // XP2 declaration 0x2ceb8d0
    static int32 lGetFavorPerTurn(lua_State * L);
    // XP2 declaration 0x2ceb990
    static int32 lCalcFavorPerTurnFromAlliances(lua_State * L);
};

} // namespace GameCore::Lua::XP2
