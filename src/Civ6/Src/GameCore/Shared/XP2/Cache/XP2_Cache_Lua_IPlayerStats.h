#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerStats.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IPlayerStats : public GameCore::Cache::Lua::IPlayerStats {
public:
    // XP2 declaration 0x2813fe0
    static void Register(lua_State * L);
    // XP2 declaration 0x2814050
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2814170
    static int32 lGetDiplomaticVictoryPoints(lua_State * L);
    // XP2 declaration 0x28141c0
    static int32 lGetDiplomaticVictoryPointsTooltip(lua_State * L);
    // XP2 declaration 0x2814260
    static int32 lGetScienceVictoryPoints(lua_State * L);
    // XP2 declaration 0x2814270
    static int32 lGetScienceVictoryPointsPerTurn(lua_State * L);
    // XP2 declaration 0x2814280
    static int32 lGetScienceVictoryPointsTotalNeeded(lua_State * L);
    // XP2 declaration 0x2814290
    static int32 lGetHasRevivedPlayer(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
