#pragma once

namespace GameCore::Player { struct Instance; }

namespace Simulation::Modifiers {

// The simulator's current context exposes the live player manager through its stream.
const GameCore::Player::Instance& CityEffectOwner(int owner);

} // namespace Simulation::Modifiers
