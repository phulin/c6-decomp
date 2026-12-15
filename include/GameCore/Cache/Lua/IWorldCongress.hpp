#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Cache::Lua {

class IWorldCongress : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager> {
public:
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27b6260
    static int32_t lGetResolutions(lua_State * L);
    // XP2 declaration 0x27b6e20
    static int32_t lGetVotesandFavorCost(lua_State * L);
    // XP2 declaration 0x27b6fa0
    static int32_t lGetMeetingStatus(lua_State * L);
    // XP2 declaration 0x27b70b0
    static int32_t lGetProposals(lua_State * L);
    // XP2 declaration 0x27b8230
    static int32_t lGetEmergencies(lua_State * L);
    // XP2 declaration 0x27b8b20
    static int32_t lIsInSession(lua_State * L);
    // XP2 declaration 0x27b8b60
    static int32_t lGetReview(lua_State * L);
    // XP2 declaration 0x27b9ec0
    static int32_t lGetTurnsUntilSpecialSessionAllowed(lua_State * L);
    // XP2 declaration 0x27b9f00
    static int32_t lGetPreviousVotesOnResolution(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
    static const char* GetTypeName();
};

} // namespace GameCore::Cache::Lua
