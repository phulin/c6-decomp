#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerWMDs : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs> {
public:
    // Linux XP2 RVA 0x279e9d0
    static const char* GetTypeName() { return "CachePlayerWMDs"; }
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27aabf0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27aac70
    static int32_t lGetWeaponCount(lua_State * L);
    // XP2 declaration 0x27aacc0
    static int32_t lCanDeployWMD(lua_State * L);
public:
    IPlayerWMDs();
};

} // namespace GameCore::Cache::Lua
