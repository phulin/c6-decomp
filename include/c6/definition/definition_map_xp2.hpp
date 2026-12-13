#pragma once

#include "c6/definition/definition_i_properties.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Definition::Map_XP2
    // XP2 declaration 0x223ec10
    Map_XP2();
    // XP2 declaration 0x227dee0
    // XP2 declaration 0x227df10
    virtual ~Map_XP2();  // virtual slot 0
    // No separate body
    Map_XP2(const GameCore::Definition::Map_XP2 &);
    // No separate body
    Map_XP2(GameCore::Definition::Map_XP2 &&);
    // No separate body
    GameCore::Definition::Map_XP2 & operator=(const GameCore::Definition::Map_XP2 &);
    // No separate body
    GameCore::Definition::Map_XP2 & operator=(GameCore::Definition::Map_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223ec50
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e4c20
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231ce70
    const char * GetTypeName() const;
    // XP2 declaration 0x223ec60
    void SetCO2For1DegreeTempRise(int32 cO2For1DegreeTempRise);
    // XP2 declaration 0x223ec70
    void SetDesertPlotCountToLabel(int32 desertPlotCountToLabel);
    // XP2 declaration 0x223ec80
    void SetLakePlotCountToLabel(int32 lakePlotCountToLabel);
    // No separate body
    const char * GetMapSizeType() const;
    // No separate body
    uint32 GetMapSizeTypeHash() const;
    // XP2 declaration 0x22025b0
    void SetMapSizeType(const char * mapSizeType);
    // XP2 declaration 0x223ec90
    void SetMountainPlotCountToLabel(int32 mountainPlotCountToLabel);
    // XP2 declaration 0x223eca0
    void SetOceanPlotCountToLabel(int32 oceanPlotCountToLabel);
    // XP2 declaration 0x223ecb0
    void SetSeaPlotCountToLabel(int32 seaPlotCountToLabel);
    // XP2 declaration 0x231ce40
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_MapSizeType;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Map_XP2CollectionBuilder
namespace GameCore::Definition {
class Map_XP2CollectionBuilder {
public:
    // XP2 declaration 0x22025f0
    static GameCore::Definition::Map_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202720
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202730
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
