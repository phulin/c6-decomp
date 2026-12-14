#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IPlayerVisibilityManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager> {
public:
    // XP2 declaration 0x2cdf270
    static GameCore::Map::Player::Visibility::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cdf280
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cdf2b0
    static int32_t lGetPlayerVisibility(lua_State * L);
    // XP2 declaration 0x2cdf2e0
    static int32_t lIsVisibleToNonOwner(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce9660
    static const char* GetInstanceName() { return "PlayerVisibilityManager"; }
};

} // namespace GameCore::Lua
