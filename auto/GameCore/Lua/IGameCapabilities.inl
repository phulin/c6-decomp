#pragma once
#include "GameCore/Lua/IGameCapabilities.hpp"
#include "uint.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Game/Capabilities/Functions.hpp"
namespace GameCore::Lua {
inline const char * IGameCapabilities::GetInstanceName() { return "GameCapabilities"; }
}
namespace GameCore::Lua {
inline Game::Capabilities::Manager* IGameCapabilities::GetInstance(lua_State*, int) {
    return const_cast<Game::Capabilities::Manager*>(&Game::Capabilities::Get());
}
}
