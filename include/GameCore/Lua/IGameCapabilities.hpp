#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IGameCapabilities : public GameCore::Lua::StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager> {
public:
    // Linux XP2 RVA 0x2ce9ad0
    static const char* GetInstanceName() { return "GameCapabilities"; }
    // XP2 declaration 0x2d3e7e0
    static GameCore::Game::Capabilities::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2d3e7f0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2d3e810
    static int32_t lHasCapability(lua_State * L);
};

} // namespace GameCore::Lua
