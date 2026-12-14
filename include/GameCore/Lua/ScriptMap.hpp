#pragma once

#include "GameCore/Lua/api.hpp"
#include "c6/initialization/map_script.hpp"

#include "GameCore/Definition/PropertyManagerAccessor.hpp"

#include <array>
#include <map>
#include <span>

namespace c6::climate { struct Manager; }
namespace c6::map_turn { struct FloodSettings; }
namespace c6::cleanup_orders { struct World; }
namespace c6::district_placement { struct World; }
namespace c6::modifiers::events { struct Objects; }

namespace c6 { struct Rebase; }
namespace c6::ranged_operations { struct Actor; }
namespace c6::unit_lifetime { struct Manager; }
namespace c6::unit_upgrade { struct Manager; }

namespace GameCore::Lua {

// Borrowed for one initialized grid and Lua state. Keep plot views stable
// while the scoped instance cache holds their addresses.
struct ScriptMapBindings {
    c6::initialization::ScriptMap map;
    c6::map_turn::RiverManager& rivers;
    // Preserve the identity of each manager slot across allocation changes.
    std::array<PlayerReference, 65> players{};
    std::map<int, c6::plot_views::Instance> plots{};

    const c6::map_turn::FloodSettings* flood_settings = nullptr;
    Definition::PropertyManager propertyNames{};
    c6::cleanup_orders::World* playerProperties = nullptr;
    // Borrow the placement roster and game effects object cache for this world.
    c6::district_placement::World* districts = nullptr;
    c6::modifiers::events::Objects* objects = nullptr;

    // Borrow the unit roster and each owner's live training, health and movement services.
    c6::unit_lifetime::Manager* units = nullptr;
    std::map<int, c6::unit_upgrade::Manager*> upgrades{};
    std::map<int, c6::Rebase*> rebases{};

    // Shared, read-only snapshot for non-gameplay Lua states.
    const c6::climate::Manager* cachedClimate = nullptr;

    // Anti-air modifiers live on the active ranged actors.
    std::span<c6::ranged_operations::Actor* const> rangedActors{};

    c6::plot_views::Instance* PlotView(const c6::Map::Plot* plot) {
        if (!plot) return nullptr;
        auto it = plots.try_emplace(plot->index, map.world.GetTerrainBuilder(), *plot, map.world.regions.owners);
        return &it.first->second;
    }

    void Bind(lua_State* L);
    static ScriptMapBindings& Get(lua_State* L);
    PlayerTypes PlayerID(PlayerReference* reference);
};

} // namespace GameCore::Lua
