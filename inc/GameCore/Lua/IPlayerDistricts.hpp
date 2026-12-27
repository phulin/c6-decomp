#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Districts; }
struct lua_State;

#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IPlayerDistricts : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts> {
public:
    // XP2 declaration 0x2cd97a0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cd9820
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cd9810
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd6200
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cd9960
    static int32 lMembers(lua_State * L);
    // XP2 declaration 0x2cd98d0
    static int32 lMembersAux(lua_State * L);
    // XP2 declaration 0x2cd9990
    static int32 lGetCount(lua_State * L);
    // XP2 declaration 0x2cd99d0
    static int32 lFindID(lua_State * L);
};

} // namespace GameCore::Lua
