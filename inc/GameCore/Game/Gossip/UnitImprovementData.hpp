#pragma once

#include "Libraries.hpp"

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/UnitTypes.hpp"

namespace GameCore::Game::Gossip {

struct UnitImprovementData {
    GameCore::UnitTypes eUnit;
    GameCore::ImprovementTypes eImprovement;
};

} // namespace GameCore::Game::Gossip
