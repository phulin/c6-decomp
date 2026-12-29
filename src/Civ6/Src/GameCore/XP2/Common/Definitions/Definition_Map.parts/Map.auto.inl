#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Map::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Map::SetContinents(int32 continents) {
    this->m_Continents = continents;
}
inline void GameCore::Definition::Map::SetDefaultPlayers(int32 defaultPlayers) {
    this->m_DefaultPlayers = defaultPlayers;
}
inline void GameCore::Definition::Map::SetEstimatedNumCities(int32 estimatedNumCities) {
    this->m_EstimatedNumCities = estimatedNumCities;
}
inline void GameCore::Definition::Map::SetFeatureGrainChange(int32 featureGrainChange) {
    this->m_FeatureGrainChange = featureGrainChange;
}
inline void GameCore::Definition::Map::SetFogTilesPerBarbarianCamp(int32 fogTilesPerBarbarianCamp) {
    this->m_FogTilesPerBarbarianCamp = fogTilesPerBarbarianCamp;
}
inline void GameCore::Definition::Map::SetGridHeight(int32 gridHeight) {
    this->m_GridHeight = gridHeight;
}
inline void GameCore::Definition::Map::SetGridWidth(int32 gridWidth) {
    this->m_GridWidth = gridWidth;
}
inline void GameCore::Definition::Map::SetNumCitiesPolicyCostMod(int32 numCitiesPolicyCostMod) {
    this->m_NumCitiesPolicyCostMod = numCitiesPolicyCostMod;
}
inline void GameCore::Definition::Map::SetNumCitiesTechCostMod(int32 numCitiesTechCostMod) {
    this->m_NumCitiesTechCostMod = numCitiesTechCostMod;
}
inline void GameCore::Definition::Map::SetNumCitiesUnhealthPercent(int32 numCitiesUnhealthPercent) {
    this->m_NumCitiesUnhealthPercent = numCitiesUnhealthPercent;
}
inline void GameCore::Definition::Map::SetNumNaturalWonders(int32 numNaturalWonders) {
    this->m_NumNaturalWonders = numNaturalWonders;
}
inline void GameCore::Definition::Map::SetPlateValue(int32 plateValue) {
    this->m_PlateValue = plateValue;
}
inline void GameCore::Definition::Map::SetResearchPercent(int32 researchPercent) {
    this->m_ResearchPercent = researchPercent;
}
inline void GameCore::Definition::Map::SetTargetNumCities(int32 targetNumCities) {
    this->m_TargetNumCities = targetNumCities;
}
inline void GameCore::Definition::Map::SetTerrainGrainChange(int32 terrainGrainChange) {
    this->m_TerrainGrainChange = terrainGrainChange;
}
inline void GameCore::Definition::Map::SetUnitNameModifier(int32 unitNameModifier) {
    this->m_UnitNameModifier = unitNameModifier;
}
inline int32 GameCore::Definition::Map::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Map::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Map::GetTypeHash() const {
    return m_MapSizeTypeHash;
}
inline uint32 GameCore::Definition::Map::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline uint32 GameCore::Definition::Map::GetMapSizeTypeHash() const {
    return m_MapSizeTypeHash;
}
inline int32 GameCore::Definition::Map::GetGridWidth() const {
    return m_GridWidth;
}
inline int32 GameCore::Definition::Map::GetGridHeight() const {
    return m_GridHeight;
}
inline int32 GameCore::Definition::Map::GetContinents() const {
    return m_Continents;
}
namespace GameCore::Definition {
inline void Map::SetMapSizeType(const char * mapSizeType) {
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
inline void Map::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Map::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Map::GetTypeName() const {
    return m_MapSizeType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Map::GetMapSizeType() const {
    return m_MapSizeType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Map::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline const Map_GreatPersonClassReferenceCollection & Map::GetGreatPersonClassesReference() const {
    return m_GreatPersonClassesReference;
}
}
namespace GameCore::Definition {
inline void Map::SetGreatPersonClassesReference(Map_GreatPersonClassReferenceCollection && greatPersonClassesReference) {
    m_GreatPersonClassesReference = std::move(greatPersonClassesReference);
}
}
