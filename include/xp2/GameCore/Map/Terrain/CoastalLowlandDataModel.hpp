#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Terrain {

class CoastalLowlandDataModel {
protected:
    CoastalLowlandDataModel() = default;
public:
    // XP2 declaration 0x2817900
    ~CoastalLowlandDataModel();
    // XP2 declaration 0x2dedbd0
    // DWARF: CoastalLowlandDataModel(GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType * pkParent);
    CoastalLowlandDataModel(xp2::Type<"GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType"> * pkParent);
private:
    xp2::Type<"GameCore::Map::Terrain::CoastalLowlandDataModel::BuildingTypesArray"> m_aFloodProtectionBuildingTypes;  // 0x0
    xp2::Type<"GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType"> * m_pkParent;  // 0x20
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel>"> m_aCoastalLowlands;  // 0x28
};

} // namespace xp2::GameCore::Map::Terrain
