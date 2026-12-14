#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerVisibilityManager : public GameCore::Lua::StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager">> {
public:
    // XP2 declaration 0x27aa920
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27aa990
    // DWARF: static GameCore::Cache::Map::Player::Visibility::Manager * GetInstance(lua_State *, int);
    static GameCore::Cache::Map::Player::Visibility::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x27aa9a0
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x27aa9e0
    // DWARF: static int32 lGetPlayerVisibility(lua_State * L);
    static int32_t lGetPlayerVisibility(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27aaa10
    // DWARF: static int32 lIsVisibleToNonOwner(lua_State * L);
    static int32_t lIsVisibleToNonOwner(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27aaa60
    IPlayerVisibilityManager();
    // XP2 declaration 0x27aab70
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Cache::Lua
