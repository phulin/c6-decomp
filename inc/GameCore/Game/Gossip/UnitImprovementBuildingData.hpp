#pragma once

#include "Libraries.hpp"

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/UnitTypes.hpp"

namespace GameCore::Game::Gossip {

struct UnitImprovementBuildingData {
    GameCore::UnitTypes eUnit;
    GameCore::ImprovementTypes eImprovement;
    GameCore::BuildingTypes eBuilding;
    GameCore::DistrictTypes eDistrict;
};

} // namespace GameCore::Game::Gossip
