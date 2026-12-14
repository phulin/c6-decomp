#pragma once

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

};
}
