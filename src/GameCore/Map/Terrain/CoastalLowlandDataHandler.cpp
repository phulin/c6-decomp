#include "GameCore/Map/Terrain/CoastalLowlandDataHandler.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::Map::Terrain {

// XP2 pending 0x2df22f0
CoastalLowlandDataHandler::CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, ::c6::FAutoArchive & kParentArchive) {
    /* XP2 assembly
    0x2df22f0: jmp    1fa6e30 <GameCore::Map::Terrain::CoastalLowlandDataModel::CoastalLowlandDataModel(GameCore::Map::IInstance*, FAutoArchive&)@plt>
    */
    xp2::unimplemented(0x2df22f0);
}

} // namespace GameCore::Map::Terrain
