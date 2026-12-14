#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IPlayerCities : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities> {
public:
    // Linux XP2 RVA 0x2cd61f0
    static const char* GetTypeName() { return "PlayerCities"; }
    // XP2 declaration 0x2cd62e0
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cd64a0
    static int32_t lMembersAux(lua_State * L);
    // XP2 declaration 0x2cd6530
    static int32_t lMembers(lua_State * L);
    // XP2 declaration 0x2cd6560
    static int32_t lGetCount(lua_State * L);
    // XP2 declaration 0x2cd65a0
    static int32_t lFindID(lua_State * L);
    // XP2 declaration 0x2cd65f0
    static int32_t lGetCapitalCity(lua_State * L);
    // XP2 declaration 0x2cd6620
    static int32_t lGetOriginalCapitalCity(lua_State * L);
    // XP2 declaration 0x2cd6650
    static int32_t lFindClosest(lua_State * L);
    // XP2 declaration 0x2cd6700
    static int32_t lCreate(lua_State * L);
    // XP2 declaration 0x2cd67f0
    static int32_t lDestroy(lua_State * L);
    // XP2 declaration 0x2cd6840
    static int32_t lIsValidFoundLocation(lua_State * L);
public:
    // Linux XP2 RVA 0x2cd68d0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
};

} // namespace GameCore::Lua
