#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IGameCapabilities : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager">> {
public:
    // XP2 declaration 0x2ce9ad0
    static const char * GetInstanceName();
    // XP2 declaration 0x2d3e7e0
    // DWARF: static GameCore::Game::Capabilities::Manager * GetInstance(lua_State *, int);
    static GameCore::Game::Capabilities::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2d3e7f0
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2d3e810
    // DWARF: static int32 lHasCapability(lua_State * L);
    static int32_t lHasCapability(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
