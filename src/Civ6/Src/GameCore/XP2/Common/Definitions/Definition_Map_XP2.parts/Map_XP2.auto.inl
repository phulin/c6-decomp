#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_XP2.h"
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
