#pragma once

#include "XP2/Types.hpp"
#include <optional>

namespace Simulation {
// Operation protection snapshots the short horizon once per team.
// Homeland reads it while evaluating each eligible promotion.
GameCore::UnitPromotionTypes ChooseUnitPromotion(GameCore::Player::Instance&, GameCore::Unit::Instance&,
                                                 std::optional<int> teamHorizon = {});
}
