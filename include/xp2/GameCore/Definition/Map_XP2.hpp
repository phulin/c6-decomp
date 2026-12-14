#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Map_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22025b0
    void SetMapSizeType(const char * mapSizeType);
    // XP2 declaration 0x223ec10
    Map_XP2();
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
    virtual ~Map_XP2();
    // XP2 declaration 0x22e4c20
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ce40
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ce70
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_MapSizeTypeHash;  // 0x18
    int32_t m_CO2For1DegreeTempRise;  // 0x1c
    int32_t m_DesertPlotCountToLabel;  // 0x20
    int32_t m_LakePlotCountToLabel;  // 0x24
    int32_t m_MountainPlotCountToLabel;  // 0x28
    int32_t m_OceanPlotCountToLabel;  // 0x2c
    int32_t m_SeaPlotCountToLabel;  // 0x30
    String::Basic m_MapSizeType;  // 0x38
};

} // namespace xp2::GameCore::Definition
