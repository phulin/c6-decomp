#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerVisibilityManager : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager">> {
public:
    // XP2 declaration 0x2cdf270
    // DWARF: static GameCore::Map::Player::Visibility::Manager * GetInstance(lua_State *, int);
    static GameCore::Map::Player::Visibility::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2cdf280
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cdf2b0
    // DWARF: static int32 lGetPlayerVisibility(lua_State * L);
    static int32_t lGetPlayerVisibility(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdf2e0
    // DWARF: static int32 lIsVisibleToNonOwner(lua_State * L);
    static int32_t lIsVisibleToNonOwner(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce9660
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
