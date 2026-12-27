#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Cache/Game/GreatPeople.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua {

class IGameGreatPeople : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople> {
public:
    // XP2 declaration 0x278efd0
    static void Register(lua_State * L);
    // XP2 declaration 0x278f050
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x278f040
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x278b1f0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x278f720
    static int32 lGetRecruitCost(lua_State * L);
    // XP2 declaration 0x278f730
    static int32 lCanRecruitPerson(lua_State * L);
    // XP2 declaration 0x278f740
    static int32 lGetRejectCost(lua_State * L);
    // XP2 declaration 0x278f750
    static int32 lCanRejectPerson(lua_State * L);
    // XP2 declaration 0x278f760
    static int32 lGetPatronizeCost(lua_State * L);
    // XP2 declaration 0x278f770
    static int32 lCanPatronizePerson(lua_State * L);
    // XP2 declaration 0x278f220
    static int32 lGetEarnConditionsText(lua_State * L);
    // XP2 declaration 0x278f2b0
    static int32 lCountPeopleReceivedByPlayer(lua_State * L);
    // XP2 declaration 0x278f310
    static int32 lGetTimeline(lua_State * L);
    // XP2 declaration 0x278f380
    static int32 lGetPastTimeline(lua_State * L);
    // XP2 declaration 0x278f3f0
    static int32 lTimelineHelper(lua_State * L, const GameCore::Cache::Game::GreatPeople::TimelineVector & timeline);
};

} // namespace GameCore::Cache::Lua
