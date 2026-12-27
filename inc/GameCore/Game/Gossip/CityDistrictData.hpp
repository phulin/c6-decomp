#pragma once

#include "Libraries.hpp"

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/IDType.hpp"
#include "uint.hpp"

namespace GameCore::Game::Gossip {

struct CityDistrictData {
    GameCore::IDType cityID;
    GameCore::DistrictTypes eDistrict;
};

} // namespace GameCore::Game::Gossip
