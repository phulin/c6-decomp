#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/IPlayerStats.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IPlayerStats : public GameCore::Cache::Lua::IPlayerStats {
public:
    // XP2 declaration 0x2813fe0
    static void Register(lua_State * L);
    // XP2 declaration 0x2814050
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2814170
    static int32_t lGetDiplomaticVictoryPoints(lua_State * L);
    // XP2 declaration 0x28141c0
    static int32_t lGetDiplomaticVictoryPointsTooltip(lua_State * L);
public:
    // XP2 declaration 0x2814240
    IPlayerStats();
protected:
    // XP2 declaration 0x2814260
    static int32_t lGetScienceVictoryPoints(lua_State * L);
    // XP2 declaration 0x2814270
    static int32_t lGetScienceVictoryPointsPerTurn(lua_State * L);
    // XP2 declaration 0x2814280
    static int32_t lGetScienceVictoryPointsTotalNeeded(lua_State * L);
    // XP2 declaration 0x2814290
    static int32_t lGetHasRevivedPlayer(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
