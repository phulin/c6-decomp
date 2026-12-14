#pragma once

#include "c6/components/archaeology.hpp"
#include "c6/great_people/great_people.hpp"

#include <algorithm>

namespace c6::components {

// Local factory bindings for managers also borrowed by the turn and unit systems.
struct GameArchaeologyComponent final : Component {
    archaeology::World& world;
    static const archaeology::World* Get(const Game&);
    static archaeology::World* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
    static std::unique_ptr<GameArchaeologyComponent> CreateComponent(archaeology::World&);
    explicit GameArchaeologyComponent(archaeology::World& world) : world(world) {}
    void Initialize() override { world.Initialize(); }
    void Uninitialize() override { world.Uninitialize(); }
};

struct GreatPeopleComponent final : Component {
    initialization::Initializer& game;
    great_people::GreatPeople& people;
    static const great_people::GreatPeople* Get(const Game&);
    static great_people::GreatPeople* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
    static std::unique_ptr<GreatPeopleComponent> CreateComponent(initialization::Initializer&, great_people::GreatPeople&);
    GreatPeopleComponent(initialization::Initializer& game, great_people::GreatPeople& people)
        : game(game), people(people) {}
    void Initialize() override {
        const bool has_game_eras = Game::IsInstanced(game) &&
            std::ranges::any_of(Game::Get(game).live, [](const LiveEntry& entry) {
                return entry.name == "GameEras" && entry.instance;
            });
        people.Initialize(&game, has_game_eras);
    }
    void Uninitialize() override { people.Uninitialize(); }
};

} // namespace c6::components
