#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class GreatPeople; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IGameGreatPeople : public GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople> {
public:
    // XP2 declaration 0x2cbd350
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cbd880
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cb55c0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cbd890
    static int32 lIsClassAvailable(lua_State * L);
    // XP2 declaration 0x2cbd8a0
    static int32 lGetRecruitCost(lua_State * L);
    // XP2 declaration 0x2cbd8b0
    static int32 lCanRecruitPerson(lua_State * L);
    // XP2 declaration 0x2cbd8c0
    static int32 lGetRejectCost(lua_State * L);
    // XP2 declaration 0x2cbd8d0
    static int32 lCanRejectPerson(lua_State * L);
    // XP2 declaration 0x2cbd8e0
    static int32 lGetPatronizeCost(lua_State * L);
    // XP2 declaration 0x2cbd8f0
    static int32 lCanPatronizePerson(lua_State * L);
    // XP2 declaration 0x2cbd540
    static int32 lGetTimeline(lua_State * L);
    // XP2 declaration 0x2cbd690
    static int32 lRecruitPerson(lua_State * L);
    // XP2 declaration 0x2cbd6e0
    static int32 lCreatePerson(lua_State * L);
    // XP2 declaration 0x2cbd770
    static int32 lGrantPerson(lua_State * L);
};

} // namespace GameCore::Lua
