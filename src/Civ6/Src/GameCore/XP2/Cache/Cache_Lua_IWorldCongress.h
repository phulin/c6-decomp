#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Congress { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IWorldCongress : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager> {
public:
    // XP2 declaration 0x27b60c0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27ba6a0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27ba9d0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27b6260
    static int32 lGetResolutions(lua_State * L);
    // XP2 declaration 0x27b70b0
    static int32 lGetProposals(lua_State * L);
    // XP2 declaration 0x27b8230
    static int32 lGetEmergencies(lua_State * L);
    // XP2 declaration 0x27b6e20
    static int32 lGetVotesandFavorCost(lua_State * L);
    // XP2 declaration 0x27b6fa0
    static int32 lGetMeetingStatus(lua_State * L);
    // XP2 declaration 0x27b8b20
    static int32 lIsInSession(lua_State * L);
    // XP2 declaration 0x27b8b60
    static int32 lGetReview(lua_State * L);
    // XP2 declaration 0x27b9ec0
    static int32 lGetTurnsUntilSpecialSessionAllowed(lua_State * L);
    // XP2 declaration 0x27b9f00
    static int32 lGetPreviousVotesOnResolution(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

namespace GameCore::Cache::Lua {
inline const char * IWorldCongress::GetTypeName() { return "CacheCongressManager"; }
}
