#include "GameCore/Game/Culture.hpp"
#include "Simulation/Components/Game.hpp"

#include <algorithm>

namespace Simulation::Components {

GameArchaeologyComponent::GameArchaeologyComponent(GameCore::Game::Archaeology& world) : world(world) {}

void GameArchaeologyComponent::Initialize() { world.Initialize(); }

void GameArchaeologyComponent::Uninitialize() { world.Uninitialize(); }

GreatPeopleComponent::GreatPeopleComponent(Initialization::Initializer& game, GameCore::Game::GreatPeople& people)
    : game(game), people(people) {}

void GreatPeopleComponent::Initialize() {
    const bool has_game_eras = Game::IsInstanced(game) &&
        std::ranges::any_of(Game::Get(game).live, [](const auto& entry) {
            return std::string_view(entry.name.data()) == "GameEras" && entry.instance;
        });
    people.Initialize(&game, has_game_eras);
}

void GreatPeopleComponent::Uninitialize() { people.Uninitialize(); }

} // namespace Simulation::Components
