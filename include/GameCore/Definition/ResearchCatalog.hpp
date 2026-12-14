#pragma once

#include "GameCore/Player/Culture.hpp"
#include "GameCore/Game/GlobalParameters.hpp"

namespace Simulation::Research {

// Install both sets of definitions before graph construction or stream loading.
// Throws on invalid input or a populated graph. No game state changes on failure.
void LoadResearchCatalog(const std::filesystem::path&, GameCore::Game::Techs&, GameCore::Game::Culture&);

} // namespace Simulation::Research
