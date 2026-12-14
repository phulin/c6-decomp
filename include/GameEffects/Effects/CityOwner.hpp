#pragma once

#include "GameCore/Context/Globals.hpp"
#include "Serialization/GameStream.hpp"

#include <stdexcept>

namespace Simulation::Modifiers {

// The simulator's current context exposes the live player manager through its stream.
inline const GameCore::Player::Instance& CityEffectOwner(int owner) {
    const auto* context = GameCore::Context::Globals::GetContext();
    const auto* player = context ? context->stream.game.GameGetPlayer(owner) : nullptr;
    if (!player) throw std::logic_error("missing city effect owner");
    return *player;
}

} // namespace Simulation::Modifiers
