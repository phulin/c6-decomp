#pragma once

#include "FAutoVariable.hpp"
#include <EASTL/vector.h>
#include "GameCore/Map/Terrain/CoastalLowland.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Map::Terrain {

class CoastalLowlandDataModel {
protected:
    CoastalLowlandDataModel() = default;
public:
    using ParentType = GameCore::Map::IInstance;

    // XP2 declaration 0x2817900
    ~CoastalLowlandDataModel();
    // XP2 declaration 0x2dedbd0
    CoastalLowlandDataModel(ParentType * pkParent);
private:
    using BuildingTypesArray = eastl::vector<GameCore::BuildingTypes>;

    BuildingTypesArray m_aFloodProtectionBuildingTypes;  // 0x0
    ParentType * m_pkParent;  // 0x20
    ::FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland>, GameCore::Map::Terrain::CoastalLowlandDataModel> m_aCoastalLowlands;  // 0x28
};

} // namespace GameCore::Map::Terrain
