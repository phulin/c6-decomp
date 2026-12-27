#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Player { class WMDs; }
struct lua_State;

#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerWMDs : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs> {
public:
    // XP2 declaration 0x27aab80
    static void Register(lua_State * L);
    // XP2 declaration 0x27aac00
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27aabf0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e9d0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27aac70
    static int32 lGetWeaponCount(lua_State * L);
    // XP2 declaration 0x27aacc0
    static int32 lCanDeployWMD(lua_State * L);
};

} // namespace GameCore::Cache::Lua
