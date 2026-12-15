#include "GameCore/Definition/Map_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22025b0
void Map_XP2::SetMapSizeType(const char* mapSizeType) {
    m_MapSizeType = mapSizeType ? mapSizeType : "";
    m_MapSizeTypeHash = mapSizeType ? GameCore::Utilities::MakeHash(mapSizeType) : 0;
}

// Linux XP2 RVA 0x223ec10
Map_XP2::Map_XP2() = default;

// Linux XP2 RVA 0x227dee0
// Linux XP2 RVA 0x227df10
Map_XP2::~Map_XP2() = default;

// Linux XP2 RVA 0x231ce40
void Map_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ce70
const char* Map_XP2::GetTypeName() const {
    return m_MapSizeType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x223ec50
    void Map_XP2::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e4c20
    void Map_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x223ec60
    void Map_XP2::SetCO2For1DegreeTempRise(std::int32_t cO2For1DegreeTempRise) { m_CO2For1DegreeTempRise = cO2For1DegreeTempRise; }

    // Linux XP2 RVA 0x223ec70
    void Map_XP2::SetDesertPlotCountToLabel(std::int32_t desertPlotCountToLabel) { m_DesertPlotCountToLabel = desertPlotCountToLabel; }

    // Linux XP2 RVA 0x223ec80
    void Map_XP2::SetLakePlotCountToLabel(std::int32_t lakePlotCountToLabel) { m_LakePlotCountToLabel = lakePlotCountToLabel; }

    // Linux XP2 RVA 0x223ec90
    void Map_XP2::SetMountainPlotCountToLabel(std::int32_t mountainPlotCountToLabel) { m_MountainPlotCountToLabel = mountainPlotCountToLabel; }

    // Linux XP2 RVA 0x223eca0
    void Map_XP2::SetOceanPlotCountToLabel(std::int32_t oceanPlotCountToLabel) { m_OceanPlotCountToLabel = oceanPlotCountToLabel; }

    // Linux XP2 RVA 0x223ecb0
    void Map_XP2::SetSeaPlotCountToLabel(std::int32_t seaPlotCountToLabel) { m_SeaPlotCountToLabel = seaPlotCountToLabel; }

    // Linux XP2 RVA 0x2973e30
    [[nodiscard]] std::int32_t Map_XP2::GetCO2For1DegreeTempRise() const { return m_CO2For1DegreeTempRise; }

    // Linux XP2 RVA 0x2df27e0
    [[nodiscard]] std::int32_t Map_XP2::GetDesertPlotCountToLabel() const { return m_DesertPlotCountToLabel; }

    // Linux XP2 RVA 0x2df2840
    [[nodiscard]] std::int32_t Map_XP2::GetLakePlotCountToLabel() const { return m_LakePlotCountToLabel; }

    // Linux XP2 RVA 0x2df2780
    [[nodiscard]] std::int32_t Map_XP2::GetMountainPlotCountToLabel() const { return m_MountainPlotCountToLabel; }

    // Linux XP2 RVA 0x2df29b0
    [[nodiscard]] std::int32_t Map_XP2::GetOceanPlotCountToLabel() const { return m_OceanPlotCountToLabel; }

    // Linux XP2 RVA 0x2df2920
    [[nodiscard]] std::int32_t Map_XP2::GetSeaPlotCountToLabel() const { return m_SeaPlotCountToLabel; }

    // Linux XP2 RVA 0x22e5150
    [[nodiscard]] std::uint32_t Map_XP2::GetTypeHash() const { return m_MapSizeTypeHash; }

}
