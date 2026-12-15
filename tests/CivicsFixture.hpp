#pragma once

#include "ResearchFixture.hpp"
#include "GameCore/Player/Culture.hpp"

namespace {

std::unique_ptr<GameCore::Game::Culture> Example() {
    auto game = GameCore::Game::Culture::CreateComponent();
    game->definitions = {{20, 1}, {40, 0}, {50, 1, false, true}, {70, 1, true}, {30, 0}};
    Simulation::Test::SetResearchNodes(*game, {{0}, {1}, {2, true, -256, {0, 1}}, {3}, {4, false}});
    game->iteration = {GameCore::CivicTypes{0}, GameCore::CivicTypes{1}, GameCore::CivicTypes{2}, GameCore::CivicTypes{3}};
    game->eras = {{1, {1, 4}}, {0, {0, 2, 3}}};
    game->boosts = {{1, 40}, {2, 40}, {1, 100}, {3, 40}, {4, 50}};
    return game;
}

} // namespace
