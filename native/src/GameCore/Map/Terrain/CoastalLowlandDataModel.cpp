#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::Map {

// Linux XP2 RVA 0x2df2700
const GameCore::Map::Terrain::CoastalLowlandList & Terrain::CoastalLowlandDataModel::GetList() const {
    return m_aCoastalLowlands.get();
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2df1ec0
const GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType & Terrain::CoastalLowlandDataModel::GetParent() const {
    return *m_pkParent;
}

} // namespace GameCore::Map
