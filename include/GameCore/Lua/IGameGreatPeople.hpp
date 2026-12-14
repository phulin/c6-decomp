#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IGameGreatPeople : public GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople> {
public:
    // Linux XP2 RVA 0x2cb55c0
    static const char* GetTypeName() { return "GameGreatPeople"; }
    // XP2 declaration 0x2cbd350
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cbd540
    static int32_t lGetTimeline(lua_State * L);
    // XP2 declaration 0x2cbd690
    static int32_t lRecruitPerson(lua_State * L);
    // XP2 declaration 0x2cbd6e0
    static int32_t lCreatePerson(lua_State * L);
    // XP2 declaration 0x2cbd770
    static int32_t lGrantPerson(lua_State * L);
public:
    // Linux XP2 RVA 0x2cbd880
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2cbd890
    static int32_t lIsClassAvailable(lua_State * L);
    // XP2 declaration 0x2cbd8a0
    static int32_t lGetRecruitCost(lua_State * L);
    // XP2 declaration 0x2cbd8b0
    static int32_t lCanRecruitPerson(lua_State * L);
    // XP2 declaration 0x2cbd8c0
    static int32_t lGetRejectCost(lua_State * L);
    // XP2 declaration 0x2cbd8d0
    static int32_t lCanRejectPerson(lua_State * L);
    // XP2 declaration 0x2cbd8e0
    static int32_t lGetPatronizeCost(lua_State * L);
    // XP2 declaration 0x2cbd8f0
    static int32_t lCanPatronizePerson(lua_State * L);
};

} // namespace GameCore::Lua
