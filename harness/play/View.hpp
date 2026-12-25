#pragma once

#include "policies/Decision.hpp"

namespace GameCore::Player { class Instance; }

namespace Play {

// What this player knows of its own civilization.
Policies::Observation Observe(const GameCore::Player::Instance& player);

} // namespace Play
