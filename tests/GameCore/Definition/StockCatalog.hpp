#pragma once

#include "GameCore/Definition/Repository.hpp"

namespace GameCore::Game {

struct Techs;

struct Culture;

} // namespace GameCore::Game

namespace Simulation::Test {
std::unique_ptr<GameCore::Definition::Repository> stock_catalog(
    const char* path, GameCore::Game::Techs& techs, GameCore::Game::Culture& culture);
}
