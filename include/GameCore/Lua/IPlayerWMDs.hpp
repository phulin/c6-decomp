#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IPlayerWMDs : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs> {
public:
    // Linux XP2 RVA 0x2cd6290
    static const char* GetTypeName() { return "PlayerWMDs"; }
    // XP2 declaration 0x2cdf370
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cdf400
    static int32_t lGetWeaponCount(lua_State * L);
    // XP2 declaration 0x2cdf450
    static int32_t lCanDeployWMD(lua_State * L);
    // XP2 declaration 0x2cdf4b0
    static int32_t lChangeWeaponCount(lua_State * L);
public:
    // Linux XP2 RVA 0x2cdf500
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
};

} // namespace GameCore::Lua
