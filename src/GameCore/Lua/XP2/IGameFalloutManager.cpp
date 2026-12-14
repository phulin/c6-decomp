#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Lua/XP2/IGameFalloutManager.hpp"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2cead60
void IGameFalloutManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameFalloutManager>();
}

// Linux XP2 RVA 0x2ceadd0
void IGameFalloutManager::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IGameFalloutManager::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "GetReactorCount", lGetReactorCount);
    GameCore::Lua::detail::setMethod(L, t, "GetReactorByIndex", lGetReactorByIndex);
}

// Linux XP2 RVA 0x2ceae40
int32_t IGameFalloutManager::lGetReactorByIndex(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    auto& world = ScriptMapBindings::Get(L).map.world;
    const auto* reactor = manager->GetReactorByIndex(int(lua_tointeger(L, 2)));
    if (!reactor) return 0;
    lua_createtable(L, 0, 5);
    auto field = [L](const char* key, int value) {
        lua_pushinteger(L, value);
        lua_setfield(L, -2, key);
    };
    field("PlotIndex", reactor->plot);
    field("Owner", static_cast<int>(reactor->owner));
    int city = -1;
    if (world.grid.GetPlot(reactor->plot)) {
        const auto& plot = world.build.yields.plots.at(reactor->plot);
        city = int(Simulation::TeleportOperations::GetOwningCity(plot).GetID());
    }
    field("CityID", city);
    field("Age", reactor->age);
    field("LastAccidentTurn", reactor->last_accident);
    return 1;
}

// Linux XP2 RVA 0x2ceb090
IGameFalloutManager::IGameFalloutManager() = default;

// Linux XP2 RVA 0x2ceb0b0
int32_t IGameFalloutManager::lGetReactorCount(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Game::Fallout::Manager::GetReactorCount);
}

} // namespace GameCore::Lua::XP2
