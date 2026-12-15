#pragma once

#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/GreatPeople.hpp"

#include <algorithm>

namespace Simulation::Components {

// Local factory bindings for managers also borrowed by the turn and unit systems.
struct GameArchaeologyComponent final : Component {
    GameCore::Game::Archaeology& world;
    static const GameCore::Game::Archaeology* Get(const Game&);
    static GameCore::Game::Archaeology* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
    static std::unique_ptr<GameArchaeologyComponent> CreateComponent(GameCore::Game::Archaeology&);
    explicit GameArchaeologyComponent(GameCore::Game::Archaeology& world);
    void Initialize() override;
    void Uninitialize() override;
};

struct GreatPeopleComponent final : Component {
    Initialization::Initializer& game;
    GameCore::Game::GreatPeople& people;
    static const GameCore::Game::GreatPeople* Get(const Game&);
    static GameCore::Game::GreatPeople* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
    static std::unique_ptr<GreatPeopleComponent> CreateComponent(Initialization::Initializer&, GameCore::Game::GreatPeople&);
    GreatPeopleComponent(Initialization::Initializer& game, GameCore::Game::GreatPeople& people);
    void Initialize() override;
    void Uninitialize() override;
};

} // namespace Simulation::Components
