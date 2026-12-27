#pragma once

#include "Libraries.hpp"

#include "GameCore/UnitPromotionTypes.hpp"
#include "GameCore/UnitTypes.hpp"

namespace GameCore::Game::Gossip {

struct UnitPromotionData {
    GameCore::UnitTypes eUnit;
    GameCore::UnitPromotionTypes ePromotion;
};

} // namespace GameCore::Game::Gossip
