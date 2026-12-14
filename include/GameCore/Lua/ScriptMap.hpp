#pragma once

#include "GameCore/Lua/API.hpp"
#include "GameCore/Map/Script.hpp"

#include "GameCore/Definition/PropertyManagerAccessor.hpp"

#include <array>
#include <map>
#include <span>

namespace GameCore::Game::Climate { struct Manager; }
namespace Simulation::MapTurn { struct FloodSettings; }
namespace Simulation::CleanupOrders { struct World; }
namespace Simulation::DistrictConstruction { struct World; }
namespace Simulation::Modifiers::Events { struct Objects; }
namespace Simulation { struct Rebase; }
namespace Simulation::RangedOperations { struct Actor; }
namespace GameCore::Unit { struct Manager; }
namespace GameCore::Unit::Upgrade { struct Manager; }

namespace GameCore::Lua {

// Borrowed for one initialized grid and Lua state. Keep plot views stable
// while the scoped instance cache holds their addresses.
struct ScriptMapBindings {
    Simulation::Initialization::ScriptMap map;
    GameCore::Map::River::Manager& rivers;
    // Preserve the identity of each manager slot across allocation changes.
    std::array<PlayerReference, 65> players{};
    std::map<int, GameCore::Map::Plot::Instance> plots{};

    const Simulation::MapTurn::FloodSettings* flood_settings = nullptr;
    Data::TypedVariantManager& propertyNames = *map.world.grid.GetPropertyValueManager();
    Simulation::CleanupOrders::World* playerProperties = nullptr;
    // Borrow the placement roster and game effects object cache for this world.
    Simulation::DistrictConstruction::World* districts = nullptr;
    Simulation::Modifiers::Events::Objects* objects = nullptr;

    // Borrow the unit roster and each owner's live training, health and movement services.
    GameCore::Unit::Manager* units = nullptr;
    std::map<int, GameCore::Unit::Upgrade::Manager*> upgrades{};
    std::map<int, Simulation::Rebase*> rebases{};

    // Shared, read-only snapshot for non-gameplay Lua states.
    const GameCore::Game::Climate::Manager* cachedClimate = nullptr;

    // Anti-air modifiers live on the active ranged actors.
    std::span<Simulation::RangedOperations::Actor* const> rangedActors{};

    GameCore::Map::Plot::Instance* PlotView(const GameCore::Map::IInstance::Plot* plot) {
        if (!plot) return nullptr;
        auto it = plots.try_emplace(plot->index, map.world.GetTerrainBuilder(), *plot, map.world.regions.owners);
        return &it.first->second;
    }

    void Bind(lua_State* L);
    static ScriptMapBindings& Get(lua_State* L);
    PlayerTypes PlayerID(PlayerReference* reference);
};

} // namespace GameCore::Lua
