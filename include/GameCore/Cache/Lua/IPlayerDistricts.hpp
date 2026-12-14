#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerDistricts : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts> {
public:
    // Linux XP2 RVA 0x279e990
    static const char* GetTypeName() { return "CachePlayerDistricts"; }
    // XP2 declaration 0x27a3520
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27a3590
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27a35a0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27a3650
    static int32_t lMembersAux(lua_State * L);
    // XP2 declaration 0x27a36e0
    static int32_t lMembers(lua_State * L);
    // XP2 declaration 0x27a3710
    static int32_t lGetCount(lua_State * L);
    // XP2 declaration 0x27a3750
    static int32_t lFindID(lua_State * L);
public:
    // XP2 declaration 0x27a37a0
    IPlayerDistricts();
};

} // namespace GameCore::Cache::Lua
