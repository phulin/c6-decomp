#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Capabilities { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IGameCapabilities : public GameCore::Lua::StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager> {
public:
    // XP2 declaration 0x2ce9ad0
    static const char * GetInstanceName();
    // XP2 declaration 0x2d3e7e0
    static GameCore::Game::Capabilities::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2d3e7f0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2d3e810
    static int32 lHasCapability(lua_State * L);
};

} // namespace GameCore::Lua
