#pragma once

#include "FAutoArchive.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"

namespace GameCore::Map::Terrain {

class CoastalLowlandDataHandler : public GameCore::Map::Terrain::CoastalLowlandDataModel {
public:
    // XP2 declaration 0x2df22f0
    // DWARF: CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, FAutoArchive & kParentArchive);
    CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, ::c6::FAutoArchive & kParentArchive);
};

} // namespace GameCore::Map::Terrain
