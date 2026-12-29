#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Map_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_MapSizeTypeHash;
    int32 m_CO2For1DegreeTempRise;
    int32 m_DesertPlotCountToLabel;
    int32 m_LakePlotCountToLabel;
    int32 m_MountainPlotCountToLabel;
    int32 m_OceanPlotCountToLabel;
    int32 m_SeaPlotCountToLabel;
    ::String::Basic m_MapSizeType;
public:
    // XP2 declaration 0x223ec10
    Map_XP2() = default;
    // XP2 declaration 0x227dee0
    // XP2 declaration 0x227df10
    Map_XP2(const GameCore::Definition::Map_XP2 &);
    Map_XP2(GameCore::Definition::Map_XP2 &&);
    GameCore::Definition::Map_XP2 & operator=(const GameCore::Definition::Map_XP2 &);
    GameCore::Definition::Map_XP2 & operator=(GameCore::Definition::Map_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223ec50
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e4c20
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e5150
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ce70
    const char * GetTypeName() const;
    // XP2 declaration 0x2973e30
    int32 GetCO2For1DegreeTempRise() const;
    // XP2 declaration 0x223ec60
    void SetCO2For1DegreeTempRise(int32 cO2For1DegreeTempRise);
    // XP2 declaration 0x2df27e0
    int32 GetDesertPlotCountToLabel() const;
    // XP2 declaration 0x223ec70
    void SetDesertPlotCountToLabel(int32 desertPlotCountToLabel);
    // XP2 declaration 0x2df2840
    int32 GetLakePlotCountToLabel() const;
    // XP2 declaration 0x223ec80
    void SetLakePlotCountToLabel(int32 lakePlotCountToLabel);
    const char * GetMapSizeType() const;
    uint32 GetMapSizeTypeHash() const;
    // XP2 declaration 0x22025b0
    void SetMapSizeType(const char * mapSizeType);
    // XP2 declaration 0x2df2780
    int32 GetMountainPlotCountToLabel() const;
    // XP2 declaration 0x223ec90
    void SetMountainPlotCountToLabel(int32 mountainPlotCountToLabel);
    // XP2 declaration 0x2df29b0
    int32 GetOceanPlotCountToLabel() const;
    // XP2 declaration 0x223eca0
    void SetOceanPlotCountToLabel(int32 oceanPlotCountToLabel);
    // XP2 declaration 0x2df2920
    int32 GetSeaPlotCountToLabel() const;
    // XP2 declaration 0x223ecb0
    void SetSeaPlotCountToLabel(int32 seaPlotCountToLabel);
    // XP2 declaration 0x231ce40
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Map_XP2; }

namespace GameCore::Definition {

class Map_XP2CollectionBuilder {
public:
    // XP2 declaration 0x22025f0
    static GameCore::Definition::Map_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202720
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202730
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Map_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Map_XP2::SetCO2For1DegreeTempRise(int32 cO2For1DegreeTempRise) {
    this->m_CO2For1DegreeTempRise = cO2For1DegreeTempRise;
}
inline void GameCore::Definition::Map_XP2::SetDesertPlotCountToLabel(int32 desertPlotCountToLabel) {
    this->m_DesertPlotCountToLabel = desertPlotCountToLabel;
}
inline void GameCore::Definition::Map_XP2::SetLakePlotCountToLabel(int32 lakePlotCountToLabel) {
    this->m_LakePlotCountToLabel = lakePlotCountToLabel;
}
inline void GameCore::Definition::Map_XP2::SetMountainPlotCountToLabel(int32 mountainPlotCountToLabel) {
    this->m_MountainPlotCountToLabel = mountainPlotCountToLabel;
}
inline void GameCore::Definition::Map_XP2::SetOceanPlotCountToLabel(int32 oceanPlotCountToLabel) {
    this->m_OceanPlotCountToLabel = oceanPlotCountToLabel;
}
inline void GameCore::Definition::Map_XP2::SetSeaPlotCountToLabel(int32 seaPlotCountToLabel) {
    this->m_SeaPlotCountToLabel = seaPlotCountToLabel;
}
inline void GameCore::Definition::Map_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Map_XP2::GetTypeHash() const {
    return m_MapSizeTypeHash;
}
inline int32 GameCore::Definition::Map_XP2::GetCO2For1DegreeTempRise() const {
    return m_CO2For1DegreeTempRise;
}
inline int32 GameCore::Definition::Map_XP2::GetMountainPlotCountToLabel() const {
    return m_MountainPlotCountToLabel;
}
inline int32 GameCore::Definition::Map_XP2::GetDesertPlotCountToLabel() const {
    return m_DesertPlotCountToLabel;
}
inline int32 GameCore::Definition::Map_XP2::GetLakePlotCountToLabel() const {
    return m_LakePlotCountToLabel;
}
inline int32 GameCore::Definition::Map_XP2::GetSeaPlotCountToLabel() const {
    return m_SeaPlotCountToLabel;
}
inline int32 GameCore::Definition::Map_XP2::GetOceanPlotCountToLabel() const {
    return m_OceanPlotCountToLabel;
}
namespace GameCore::Definition {
inline void Map_XP2::SetMapSizeType(const char * mapSizeType) {
    if (mapSizeType) {
        m_MapSizeType = mapSizeType;
        m_MapSizeTypeHash = GameCore::Utilities::MakeHash(mapSizeType);
    } else {
        m_MapSizeType.Empty();
        m_MapSizeTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Map_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
