#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IPlayerDistricts : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts> {
public:
    // Linux XP2 RVA 0x2cd6200
    static const char* GetTypeName() { return "CachePlayerDistricts"; }
    // XP2 declaration 0x2cd97a0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2cd9810
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2cd9820
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cd98d0
    static int32_t lMembersAux(lua_State * L);
    // XP2 declaration 0x2cd9960
    static int32_t lMembers(lua_State * L);
    // XP2 declaration 0x2cd9990
    static int32_t lGetCount(lua_State * L);
    // XP2 declaration 0x2cd99d0
    static int32_t lFindID(lua_State * L);
public:
    // XP2 declaration 0x2cd9a20
    IPlayerDistricts();
};

} // namespace GameCore::Lua
