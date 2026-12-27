#pragma once

#include "Libraries.hpp"

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/IDType.hpp"
#include "uint.hpp"

namespace GameCore::Game::Gossip {

struct CityBuildingData {
    GameCore::IDType cityID;
    GameCore::BuildingTypes eBuilding;
};

} // namespace GameCore::Game::Gossip
