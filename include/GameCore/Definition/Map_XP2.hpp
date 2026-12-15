#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Map_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_MapSizeTypeHash{};
    std::int32_t m_CO2For1DegreeTempRise{};
    std::int32_t m_DesertPlotCountToLabel{};
    std::int32_t m_LakePlotCountToLabel{};
    std::int32_t m_MountainPlotCountToLabel{};
    std::int32_t m_OceanPlotCountToLabel{};
    std::int32_t m_SeaPlotCountToLabel{};
    std::string m_MapSizeType{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetCO2For1DegreeTempRise(std::int32_t cO2For1DegreeTempRise);
    void SetDesertPlotCountToLabel(std::int32_t desertPlotCountToLabel);
    void SetLakePlotCountToLabel(std::int32_t lakePlotCountToLabel);
    void SetMountainPlotCountToLabel(std::int32_t mountainPlotCountToLabel);
    void SetOceanPlotCountToLabel(std::int32_t oceanPlotCountToLabel);
    void SetSeaPlotCountToLabel(std::int32_t seaPlotCountToLabel);

    [[nodiscard]] std::int32_t GetCO2For1DegreeTempRise() const;
    [[nodiscard]] std::int32_t GetDesertPlotCountToLabel() const;
    [[nodiscard]] std::int32_t GetLakePlotCountToLabel() const;
    [[nodiscard]] std::int32_t GetMountainPlotCountToLabel() const;
    [[nodiscard]] std::int32_t GetOceanPlotCountToLabel() const;
    [[nodiscard]] std::int32_t GetSeaPlotCountToLabel() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetMapSizeType(const char * mapSizeType);
    Map_XP2();
    ~Map_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
