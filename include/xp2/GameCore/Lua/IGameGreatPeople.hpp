#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IGameGreatPeople : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople">> {
public:
    // XP2 declaration 0x2cb55c0
    static const char * GetTypeName();
    // XP2 declaration 0x2cbd350
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cbd540
    // DWARF: static int32 lGetTimeline(lua_State * L);
    static int32_t lGetTimeline(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbd690
    // DWARF: static int32 lRecruitPerson(lua_State * L);
    static int32_t lRecruitPerson(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbd6e0
    // DWARF: static int32 lCreatePerson(lua_State * L);
    static int32_t lCreatePerson(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbd770
    // DWARF: static int32 lGrantPerson(lua_State * L);
    static int32_t lGrantPerson(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cbd880
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cbd890
    // DWARF: static int32 lIsClassAvailable(lua_State * L);
    static int32_t lIsClassAvailable(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbd8a0
    // DWARF: static int32 lGetRecruitCost(lua_State * L);
    static int32_t lGetRecruitCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbd8b0
    // DWARF: static int32 lCanRecruitPerson(lua_State * L);
    static int32_t lCanRecruitPerson(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbd8c0
    // DWARF: static int32 lGetRejectCost(lua_State * L);
    static int32_t lGetRejectCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbd8d0
    // DWARF: static int32 lCanRejectPerson(lua_State * L);
    static int32_t lCanRejectPerson(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbd8e0
    // DWARF: static int32 lGetPatronizeCost(lua_State * L);
    static int32_t lGetPatronizeCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbd8f0
    // DWARF: static int32 lCanPatronizePerson(lua_State * L);
    static int32_t lCanPatronizePerson(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
