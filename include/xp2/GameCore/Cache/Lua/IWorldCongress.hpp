#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IWorldCongress : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager">> {
public:
    // XP2 declaration 0x27b60c0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27b6260
    // DWARF: static int32 lGetResolutions(lua_State * L);
    static int32_t lGetResolutions(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b6e20
    // DWARF: static int32 lGetVotesandFavorCost(lua_State * L);
    static int32_t lGetVotesandFavorCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b6fa0
    // DWARF: static int32 lGetMeetingStatus(lua_State * L);
    static int32_t lGetMeetingStatus(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b70b0
    // DWARF: static int32 lGetProposals(lua_State * L);
    static int32_t lGetProposals(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b8230
    // DWARF: static int32 lGetEmergencies(lua_State * L);
    static int32_t lGetEmergencies(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b8b20
    // DWARF: static int32 lIsInSession(lua_State * L);
    static int32_t lIsInSession(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b8b60
    // DWARF: static int32 lGetReview(lua_State * L);
    static int32_t lGetReview(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b9ec0
    // DWARF: static int32 lGetTurnsUntilSpecialSessionAllowed(lua_State * L);
    static int32_t lGetTurnsUntilSpecialSessionAllowed(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b9f00
    // DWARF: static int32 lGetPreviousVotesOnResolution(lua_State * L);
    static int32_t lGetPreviousVotesOnResolution(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27ba6a0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ba9d0
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
