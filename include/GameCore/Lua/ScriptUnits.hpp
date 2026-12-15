#pragma once

#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

namespace Simulation::Initialization { struct StartingGrants; }
namespace GameCore::Lua {

GameCore::Unit::Manager& unitManager(lua_State* L);

Simulation::Initialization::StartingGrants& unitGrants(lua_State* L);

GameCore::Unit::Upgrade::Manager& unitServices(lua_State* L, const Unit::Instance& unit);

} // namespace GameCore::Lua
