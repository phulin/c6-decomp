#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"

namespace xp2::GameCore::Map::Terrain {

class CoastalLowlandDataHandler : public GameCore::Map::Terrain::CoastalLowlandDataModel {
public:
    // XP2 declaration 0x2defe80
    void ClearCoastalFlooding(const GameCore::Player::CityID kCityID);
    // XP2 declaration 0x2df22f0
    // DWARF: CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, FAutoArchive & kParentArchive);
    CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, xp2::Type<"FAutoArchive"> & kParentArchive);
};

} // namespace xp2::GameCore::Map::Terrain
