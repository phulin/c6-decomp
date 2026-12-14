#pragma once

#include "GameCore/Lua/api.hpp"
#include "c6/initialization/map_script.hpp"

#include "GameCore/Definition/PropertyManagerAccessor.hpp"

#include <array>
#include <map>

namespace c6::map_turn { struct FloodSettings; }
namespace c6::cleanup_orders { struct World; }
namespace c6::district_placement { struct World; }
namespace c6::modifiers::events { struct Objects; }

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

    void Bind(lua_State* L);
    static ScriptMapBindings& Get(lua_State* L);
    PlayerTypes PlayerID(PlayerReference* reference);
};

} // namespace GameCore::Lua
