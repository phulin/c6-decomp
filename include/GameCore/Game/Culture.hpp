#pragma once

#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/GreatPeople.hpp"

#include <algorithm>

namespace Simulation::Components {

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
