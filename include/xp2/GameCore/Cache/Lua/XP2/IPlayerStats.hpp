#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/IPlayerStats.hpp"

namespace xp2::GameCore::Cache::Lua::XP2 {

class IPlayerStats : public GameCore::Cache::Lua::IPlayerStats {
public:
    // XP2 declaration 0x2813fe0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2814050
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2814170
    // DWARF: static int32 lGetDiplomaticVictoryPoints(lua_State * L);
    static int32_t lGetDiplomaticVictoryPoints(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x28141c0
    // DWARF: static int32 lGetDiplomaticVictoryPointsTooltip(lua_State * L);
    static int32_t lGetDiplomaticVictoryPointsTooltip(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2814240
    IPlayerStats();
protected:
    // XP2 declaration 0x2814260
    // DWARF: static int32 lGetScienceVictoryPoints(lua_State * L);
    static int32_t lGetScienceVictoryPoints(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2814270
    // DWARF: static int32 lGetScienceVictoryPointsPerTurn(lua_State * L);
    static int32_t lGetScienceVictoryPointsPerTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2814280
    // DWARF: static int32 lGetScienceVictoryPointsTotalNeeded(lua_State * L);
    static int32_t lGetScienceVictoryPointsTotalNeeded(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2814290
    // DWARF: static int32 lGetHasRevivedPlayer(lua_State * L);
    static int32_t lGetHasRevivedPlayer(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua::XP2
