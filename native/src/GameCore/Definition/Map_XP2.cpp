#include "String/BasicT.inl"
#include "GameCore/Definition/Map_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x223ec50
void GameCore::Definition::Map_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x223ec60
void GameCore::Definition::Map_XP2::SetCO2For1DegreeTempRise(int32 cO2For1DegreeTempRise) {
    this->m_CO2For1DegreeTempRise = cO2For1DegreeTempRise;
}

// Linux XP2 RVA 0x223ec70
void GameCore::Definition::Map_XP2::SetDesertPlotCountToLabel(int32 desertPlotCountToLabel) {
    this->m_DesertPlotCountToLabel = desertPlotCountToLabel;
}

// Linux XP2 RVA 0x223ec80
void GameCore::Definition::Map_XP2::SetLakePlotCountToLabel(int32 lakePlotCountToLabel) {
    this->m_LakePlotCountToLabel = lakePlotCountToLabel;
}

// Linux XP2 RVA 0x223ec90
void GameCore::Definition::Map_XP2::SetMountainPlotCountToLabel(int32 mountainPlotCountToLabel) {
    this->m_MountainPlotCountToLabel = mountainPlotCountToLabel;
}

// Linux XP2 RVA 0x223eca0
void GameCore::Definition::Map_XP2::SetOceanPlotCountToLabel(int32 oceanPlotCountToLabel) {
    this->m_OceanPlotCountToLabel = oceanPlotCountToLabel;
}

// Linux XP2 RVA 0x223ecb0
void GameCore::Definition::Map_XP2::SetSeaPlotCountToLabel(int32 seaPlotCountToLabel) {
    this->m_SeaPlotCountToLabel = seaPlotCountToLabel;
}

// Linux XP2 RVA 0x22e4c20
void GameCore::Definition::Map_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22e5150
uint32 GameCore::Definition::Map_XP2::GetTypeHash() const {
    return m_MapSizeTypeHash;
}

// Linux XP2 RVA 0x2973e30
int32 GameCore::Definition::Map_XP2::GetCO2For1DegreeTempRise() const {
    return m_CO2For1DegreeTempRise;
}

// Linux XP2 RVA 0x2df2780
int32 GameCore::Definition::Map_XP2::GetMountainPlotCountToLabel() const {
    return m_MountainPlotCountToLabel;
}

// Linux XP2 RVA 0x2df27e0
int32 GameCore::Definition::Map_XP2::GetDesertPlotCountToLabel() const {
    return m_DesertPlotCountToLabel;
}

// Linux XP2 RVA 0x2df2840
int32 GameCore::Definition::Map_XP2::GetLakePlotCountToLabel() const {
    return m_LakePlotCountToLabel;
}

// Linux XP2 RVA 0x2df2920
int32 GameCore::Definition::Map_XP2::GetSeaPlotCountToLabel() const {
    return m_SeaPlotCountToLabel;
}

// Linux XP2 RVA 0x2df29b0
int32 GameCore::Definition::Map_XP2::GetOceanPlotCountToLabel() const {
    return m_OceanPlotCountToLabel;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22025b0
void Map_XP2::SetMapSizeType(const char * mapSizeType) {
    if (mapSizeType) {
        m_MapSizeType = mapSizeType;
        m_MapSizeTypeHash = GameCore::Utilities::MakeHash(mapSizeType);
    } else {
        m_MapSizeType.Empty();
        m_MapSizeTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231ce40
void Map_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ce70
const char * Map_XP2::GetTypeName() const {
    return m_MapSizeType.c_str();
}

// Linux XP2 RVA 0x223ec10
Map_XP2::Map_XP2() = default;

// Linux XP2 RVA 0x227dee0
// Linux XP2 RVA 0x227df10
Map_XP2::~Map_XP2() = default;

} // namespace GameCore::Definition
