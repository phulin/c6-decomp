#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IGameCapabilities : public GameCore::Lua::StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager> {
public:
    static const char* GetInstanceName();
    // XP2 declaration 0x2d3e7e0
    static GameCore::Game::Capabilities::Manager * GetInstance(lua_State *, int);
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2d3e810
    static int32_t lHasCapability(lua_State * L);
};

} // namespace GameCore::Lua
