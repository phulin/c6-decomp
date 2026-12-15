#pragma once

#include "GameCore/Player/Diplomacy.hpp"

namespace Simulation::Diplomacy {

// Resolve the same relation table during evaluation, selection and refresh.
inline const GameCore::Game::DiplomaticRelations* operationRelations(const Initialization::Initializer& game) {
    if (const auto* state = game.player_lifecycle.diplomacy) return &state->contacts.relations;
    return game.components ? GameCore::Game::DiplomaticRelations::Get(*game.components) : nullptr;
}

} // namespace Simulation::Diplomacy
