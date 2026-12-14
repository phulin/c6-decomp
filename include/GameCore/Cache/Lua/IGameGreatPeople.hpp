#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IGameGreatPeople : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople> {
public:
    // Linux XP2 RVA 0x278b1f0
    static const char* GetTypeName() { return "CacheGameGreatPeople"; }
    // XP2 declaration 0x278efd0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x278f040
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x278f050
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x278f220
    static int32_t lGetEarnConditionsText(lua_State * L);
    // XP2 declaration 0x278f2b0
    static int32_t lCountPeopleReceivedByPlayer(lua_State * L);
    // XP2 declaration 0x278f310
    static int32_t lGetTimeline(lua_State * L);
    // XP2 declaration 0x278f380
    static int32_t lGetPastTimeline(lua_State * L);
    // XP2 declaration 0x278f3f0
    // DWARF: static int32 lTimelineHelper(lua_State * L, const GameCore::Cache::Game::GreatPeople::TimelineVector & timeline);
    static int32_t lTimelineHelper(lua_State * L, const xp2::Type<"GameCore::Cache::Game::GreatPeople::TimelineVector"> & timeline);
public:
    // XP2 declaration 0x278f700
    IGameGreatPeople();
protected:
    // XP2 declaration 0x278f720
    static int32_t lGetRecruitCost(lua_State * L);
    // XP2 declaration 0x278f730
    static int32_t lCanRecruitPerson(lua_State * L);
    // XP2 declaration 0x278f740
    static int32_t lGetRejectCost(lua_State * L);
    // XP2 declaration 0x278f750
    static int32_t lCanRejectPerson(lua_State * L);
    // XP2 declaration 0x278f760
    static int32_t lGetPatronizeCost(lua_State * L);
    // XP2 declaration 0x278f770
    static int32_t lCanPatronizePerson(lua_State * L);
};

} // namespace GameCore::Cache::Lua
