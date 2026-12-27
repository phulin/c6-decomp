#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Cache/Lua/XP1/IPlayerDiplomacy.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IPlayerDiplomacy : public GameCore::Cache::Lua::XP1::IPlayerDiplomacy {
public:
    // XP2 declaration 0x2813890
    static void Register(lua_State * L);
    // XP2 declaration 0x2813900
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x28139e0
    static int32 lCalcFavorPerTurnFromAlliances(lua_State * L);
    // XP2 declaration 0x2813970
    static int32 lGetGrievancesAgainst(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
