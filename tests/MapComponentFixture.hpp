#pragma once

#include "GameCore/Map/Component/IInstance.hpp"
#include "Simulation/Components/Map.hpp"

namespace Simulation::Test {

struct MapComponent final : GameCore::Map::Component::IInstance {
    using IInstance::IInstance;
};

inline Components::MapFactory MapFactory(std::string_view) {
    return [](GameCore::Map::IInstance* parent) {
        return std::make_unique<MapComponent>(parent);
    };
}

} // namespace Simulation::Test
