#pragma once

#include "Simulation/Components/Map.hpp"

namespace GameCore::XP2::Map {

struct Instance final : Simulation::Components::Map {
    explicit Instance(Simulation::Components::Game&);
    void RegisterComponents() override;

    // Linux XP2 RVA 0x2d7b7c0
    ~Instance() override = default;
};

} // namespace GameCore::XP2::Map
