#pragma once

#include "Libraries.hpp"

#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/GreatPersonIndividualTypes.hpp"
#include "GameCore/UnitTypes.hpp"

namespace GameCore::Game::Gossip {

struct GreatPersonData {
    GameCore::UnitTypes eUnitType;
    GameCore::GreatPersonClassTypes eGreatPersonClassType;
    GameCore::GreatPersonIndividualTypes eGreatPersonIndividualType;
};

} // namespace GameCore::Game::Gossip
