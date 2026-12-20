#pragma once

#include "Simulation/Components/Game.hpp"

namespace GameCore::XP2::Game {

struct Instance final : Simulation::Components::Game {
    Instance(Simulation::Components::Context& parent, Simulation::Components::Resolve resolve);
    Instance(Simulation::Components::Context&, Simulation::Components::Resolve, GameCore::Configuration::Game::Instance&, GameCore::Random& map_random, Simulation::Initialization::Effects&);
    Simulation::Components::PlayerManager& CreatePlayerManager() override;
    std::unique_ptr<Simulation::Components::Map> CreateMap() override;
    void RegisterComponents() override;

public:
    // XP2 declaration 0x2d787c0
    ~Instance() override;
};

} // namespace GameCore::XP2::Game
