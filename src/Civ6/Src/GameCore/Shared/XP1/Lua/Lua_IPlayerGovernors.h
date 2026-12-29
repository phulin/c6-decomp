#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Governors; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerGovernors : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors> {
public:
    // XP2 declaration 0x2cd9d90
    static void Register(lua_State * L);
    // XP2 declaration 0x2cd9e10
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cd9e00
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cda050
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cd9ed0
    static int32 lGetGovernorPoints(lua_State * L);
    // XP2 declaration 0x2cd9ee0
    static int32 lChangeGovernorPoints(lua_State * L);
    // XP2 declaration 0x2cd9ef0
    static int32 lGetGovernorPointsSpent(lua_State * L);
};

} // namespace GameCore::Lua
