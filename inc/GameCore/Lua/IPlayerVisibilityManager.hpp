#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Player::Visibility { class Manager; }
struct lua_State;

#include "GameCore/Lua/StaticInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IPlayerVisibilityManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager> {
public:
    // XP2 declaration 0x2ce9660
    static const char * GetInstanceName();
    // XP2 declaration 0x2cdf270
    static GameCore::Map::Player::Visibility::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cdf280
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cdf2b0
    static int32 lGetPlayerVisibility(lua_State * L);
    // XP2 declaration 0x2cdf2e0
    static int32 lIsVisibleToNonOwner(lua_State * L);
};

} // namespace GameCore::Lua
