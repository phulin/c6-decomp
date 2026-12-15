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
    explicit GameArchaeologyComponent(GameCore::Game::Archaeology& world) : world(world) {}
    void Initialize() override { world.Initialize(); }
    void Uninitialize() override { world.Uninitialize(); }
};

struct GreatPeopleComponent final : Component {
    Initialization::Initializer& game;
    GameCore::Game::GreatPeople& people;
    static const GameCore::Game::GreatPeople* Get(const Game&);
    static GameCore::Game::GreatPeople* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
    static std::unique_ptr<GreatPeopleComponent> CreateComponent(Initialization::Initializer&, GameCore::Game::GreatPeople&);
    GreatPeopleComponent(Initialization::Initializer& game, GameCore::Game::GreatPeople& people)
        : game(game), people(people) {}
    void Initialize() override {
        const bool has_game_eras = Game::IsInstanced(game) &&
            std::ranges::any_of(Game::Get(game).live, [](const auto& entry) {
                return std::string_view(entry.name.data()) == "GameEras" && entry.instance;
            });
        people.Initialize(&game, has_game_eras);
    }
    void Uninitialize() override { people.Uninitialize(); }
};

} // namespace Simulation::Components
