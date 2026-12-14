#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IGameGreatPeople : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople">> {
public:
    // XP2 declaration 0x278b1f0
    static const char * GetTypeName();
    // XP2 declaration 0x278efd0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278f040
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278f050
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x278f220
    // DWARF: static int32 lGetEarnConditionsText(lua_State * L);
    static int32_t lGetEarnConditionsText(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278f2b0
    // DWARF: static int32 lCountPeopleReceivedByPlayer(lua_State * L);
    static int32_t lCountPeopleReceivedByPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278f310
    // DWARF: static int32 lGetTimeline(lua_State * L);
    static int32_t lGetTimeline(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278f380
    // DWARF: static int32 lGetPastTimeline(lua_State * L);
    static int32_t lGetPastTimeline(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278f3f0
    // DWARF: static int32 lTimelineHelper(lua_State * L, const GameCore::Cache::Game::GreatPeople::TimelineVector & timeline);
    static int32_t lTimelineHelper(xp2::Type<"lua_State"> * L, const xp2::Type<"GameCore::Cache::Game::GreatPeople::TimelineVector"> & timeline);
public:
    // XP2 declaration 0x278f700
    IGameGreatPeople();
protected:
    // XP2 declaration 0x278f720
    // DWARF: static int32 lGetRecruitCost(lua_State * L);
    static int32_t lGetRecruitCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278f730
    // DWARF: static int32 lCanRecruitPerson(lua_State * L);
    static int32_t lCanRecruitPerson(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278f740
    // DWARF: static int32 lGetRejectCost(lua_State * L);
    static int32_t lGetRejectCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278f750
    // DWARF: static int32 lCanRejectPerson(lua_State * L);
    static int32_t lCanRejectPerson(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278f760
    // DWARF: static int32 lGetPatronizeCost(lua_State * L);
    static int32_t lGetPatronizeCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278f770
    // DWARF: static int32 lCanPatronizePerson(lua_State * L);
    static int32_t lCanPatronizePerson(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
