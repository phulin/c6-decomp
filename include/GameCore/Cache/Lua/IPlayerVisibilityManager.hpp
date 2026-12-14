#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerVisibilityManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager> {
public:
    static void Register(lua_State * L);
    // XP2 declaration 0x27aa990
    static GameCore::Cache::Map::Player::Visibility::Manager * GetInstance(lua_State *, int);
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x27aa9e0
    static int32_t lGetPlayerVisibility(lua_State * L);
    // XP2 declaration 0x27aaa10
    static int32_t lIsVisibleToNonOwner(lua_State * L);
public:
    IPlayerVisibilityManager();
    // Linux XP2 RVA 0x27aab70
    static const char* GetInstanceName() { return "PlayerVisibilityManager"; }
};

} // namespace GameCore::Cache::Lua
