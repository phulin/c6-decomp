#pragma once

#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

namespace GameCore::Lua {

inline GameCore::Unit::Manager& unitManager(lua_State* L) {
    auto& host = ScriptMapBindings::Get(L);
    if (!host.units || &host.units->world.grants.game != &host.map.world.game)
        luaL_error(L, "Unit manager is not bound to this game.");
    return *host.units;
}

inline Simulation::Initialization::StartingGrants& unitGrants(lua_State* L) {
    return unitManager(L).world.grants;
}

inline GameCore::Unit::Upgrade::Manager& unitServices(lua_State* L, const Unit::Instance& unit) {
    auto& services = ScriptMapBindings::Get(L).upgrades;
    auto it = services.find(unit.owner);
    if (it == services.end() || !it->second || &it->second->live.grants != &unitGrants(L))
        luaL_error(L, "Unit effects are not bound to this owner.");
    return *it->second;
}

} // namespace GameCore::Lua
