#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Map_XP2 : public IProperties {
public:
    std::uint32_t m_MapSizeTypeHash{};
    std::int32_t m_CO2For1DegreeTempRise{};
    std::int32_t m_DesertPlotCountToLabel{};
    std::int32_t m_LakePlotCountToLabel{};
    std::int32_t m_MountainPlotCountToLabel{};
    std::int32_t m_OceanPlotCountToLabel{};
    std::int32_t m_SeaPlotCountToLabel{};

    // Linux XP2 RVA 0x2973e30
    [[nodiscard]] std::int32_t GetCO2For1DegreeTempRise() const { return m_CO2For1DegreeTempRise; }
    // Linux XP2 RVA 0x2df27e0
    [[nodiscard]] std::int32_t GetDesertPlotCountToLabel() const { return m_DesertPlotCountToLabel; }
    // Linux XP2 RVA 0x2df2840
    [[nodiscard]] std::int32_t GetLakePlotCountToLabel() const { return m_LakePlotCountToLabel; }
    // Linux XP2 RVA 0x2df2780
    [[nodiscard]] std::int32_t GetMountainPlotCountToLabel() const { return m_MountainPlotCountToLabel; }
    // Linux XP2 RVA 0x2df29b0
    [[nodiscard]] std::int32_t GetOceanPlotCountToLabel() const { return m_OceanPlotCountToLabel; }
    // Linux XP2 RVA 0x2df2920
    [[nodiscard]] std::int32_t GetSeaPlotCountToLabel() const { return m_SeaPlotCountToLabel; }
    // Linux XP2 RVA 0x22e5150
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_MapSizeTypeHash; }

public:
    // XP2 declaration 0x22025b0
    void SetMapSizeType(const char * mapSizeType);
    // XP2 declaration 0x223ec10
    static void Construct();
    // XP2 declaration 0x223ec50
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223ec60
    void SetCO2For1DegreeTempRise(int32_t cO2For1DegreeTempRise);
    // XP2 declaration 0x223ec70
    void SetDesertPlotCountToLabel(int32_t desertPlotCountToLabel);
    // XP2 declaration 0x223ec80
    void SetLakePlotCountToLabel(int32_t lakePlotCountToLabel);
    // XP2 declaration 0x223ec90
    void SetMountainPlotCountToLabel(int32_t mountainPlotCountToLabel);
    // XP2 declaration 0x223eca0
    void SetOceanPlotCountToLabel(int32_t oceanPlotCountToLabel);
    // XP2 declaration 0x223ecb0
    void SetSeaPlotCountToLabel(int32_t seaPlotCountToLabel);
    // XP2 declaration 0x227dee0
    // XP2 declaration 0x227df10
    void Destruct();
    // XP2 declaration 0x22e4c20
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ce40
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ce70
    const char * GetTypeName() const;
};
}
