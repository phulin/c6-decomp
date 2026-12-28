#include "GameCore/Cache/Lua/IWorldCongress.hpp"
#include "GameCore/Cache/Congress/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Cache/Lua/IWorldCongress.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27ba6a0
void IWorldCongress::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27ba9d0
const char * IWorldCongress::GetTypeName() { return "CacheCongressManager"; }

// Linux XP2 RVA 0x27b60c0
void IWorldCongress::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetResolutions, 0, "lGetResolutions", 0);
    lua_setfield(L, t, "GetResolutions");
    hks_pushnamedcclosure(L, lGetVotesandFavorCost, 0, "lGetVotesandFavorCost", 0);
    lua_setfield(L, t, "GetVotesandFavorCost");
    hks_pushnamedcclosure(L, lGetMeetingStatus, 0, "lGetMeetingStatus", 0);
    lua_setfield(L, t, "GetMeetingStatus");
    hks_pushnamedcclosure(L, lGetProposals, 0, "lGetProposals", 0);
    lua_setfield(L, t, "GetProposals");
    hks_pushnamedcclosure(L, lGetEmergencies, 0, "lGetEmergencies", 0);
    lua_setfield(L, t, "GetEmergencies");
    hks_pushnamedcclosure(L, lIsInSession, 0, "lIsInSession", 0);
    lua_setfield(L, t, "IsInSession");
    hks_pushnamedcclosure(L, lGetReview, 0, "lGetReview", 0);
    lua_setfield(L, t, "GetReview");
    hks_pushnamedcclosure(L, lGetTurnsUntilSpecialSessionAllowed, 0, "lGetTurnsUntilSpecialSessionAllowed", 0);
    lua_setfield(L, t, "GetTurnsUntilSpecialSessionAllowed");
    hks_pushnamedcclosure(L, lGetPreviousVotesOnResolution, 0, "lGetPreviousVotesOnResolution", 0);
    lua_setfield(L, t, "GetPreviousVotesOnResolution");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b9ec0
int32 IWorldCongress::lGetTurnsUntilSpecialSessionAllowed(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        lua_pushinteger(L, instance->GetTurnsUntilSpecialMeeting());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27b8b20
int32 IWorldCongress::lIsInSession(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        lua_pushboolean(L, instance->IsInSession());
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua
