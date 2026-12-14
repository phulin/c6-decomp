#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerWMDs : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs> {
public:
    // Linux XP2 RVA 0x279e9d0
    static const char* GetTypeName() { return "CachePlayerWMDs"; }
    // XP2 declaration 0x27aab80
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27aabf0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27aac00
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27aac70
    static int32_t lGetWeaponCount(lua_State * L);
    // XP2 declaration 0x27aacc0
    static int32_t lCanDeployWMD(lua_State * L);
public:
    // XP2 declaration 0x27aad20
    IPlayerWMDs();
};

} // namespace GameCore::Cache::Lua
