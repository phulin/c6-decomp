#pragma once

#include "GameCore/Player/Diplomacy.hpp"

namespace Simulation::Diplomacy {

// Resolve the same relation table during evaluation, selection and refresh.
const GameCore::Game::DiplomaticRelations* operationRelations(const Initialization::Initializer& game);

} // namespace Simulation::Diplomacy
