#pragma once

#include "c6/auto_archive.hpp"
#include "xp2/types.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"

namespace GameCore::Map::Terrain {

class CoastalLowlandDataHandler : public GameCore::Map::Terrain::CoastalLowlandDataModel {
public:
    // XP2 declaration 0x2defe80
    void ClearCoastalFlooding(const GameCore::Player::CityID kCityID);
    // XP2 declaration 0x2df22f0
    // DWARF: CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, FAutoArchive & kParentArchive);
    CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, ::c6::FAutoArchive & kParentArchive);
};

} // namespace GameCore::Map::Terrain
