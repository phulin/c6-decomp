#include "GameCore/Lua/ScriptUnits.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"

namespace GameCore::Lua {

GameCore::Unit::Manager& unitManager(lua_State* L) {
    auto& host = ScriptMapBindings::Get(L);
    if (!host.units || &host.units->world.grants.game != &host.map.world.game)
        luaL_error(L, "Unit manager is not bound to this game.");
    return *host.units;
}

Simulation::Initialization::StartingGrants& unitGrants(lua_State* L) {
    return unitManager(L).world.grants;
}

GameCore::Unit::Upgrade::Manager& unitServices(lua_State* L, const Unit::Instance& unit) {
    auto& services = ScriptMapBindings::Get(L).upgrades;
    auto it = services.find(unit.owner);
    if (it == services.end() || !it->second || &it->second->live.grants != &unitGrants(L))
        luaL_error(L, "Unit effects are not bound to this owner.");
    return *it->second;
}

} // namespace GameCore::Lua
