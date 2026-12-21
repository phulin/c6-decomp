#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Map.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x223e690
void GameCore::Definition::Map::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x223e6a0
void GameCore::Definition::Map::SetContinents(int32 continents) {
    this->m_Continents = continents;
}

// Linux XP2 RVA 0x223e6b0
void GameCore::Definition::Map::SetDefaultPlayers(int32 defaultPlayers) {
    this->m_DefaultPlayers = defaultPlayers;
}

// Linux XP2 RVA 0x223e6c0
void GameCore::Definition::Map::SetEstimatedNumCities(int32 estimatedNumCities) {
    this->m_EstimatedNumCities = estimatedNumCities;
}

// Linux XP2 RVA 0x223e6d0
void GameCore::Definition::Map::SetFeatureGrainChange(int32 featureGrainChange) {
    this->m_FeatureGrainChange = featureGrainChange;
}

// Linux XP2 RVA 0x223e6e0
void GameCore::Definition::Map::SetFogTilesPerBarbarianCamp(int32 fogTilesPerBarbarianCamp) {
    this->m_FogTilesPerBarbarianCamp = fogTilesPerBarbarianCamp;
}

// Linux XP2 RVA 0x223e6f0
void GameCore::Definition::Map::SetGridHeight(int32 gridHeight) {
    this->m_GridHeight = gridHeight;
}

// Linux XP2 RVA 0x223e700
void GameCore::Definition::Map::SetGridWidth(int32 gridWidth) {
    this->m_GridWidth = gridWidth;
}

// Linux XP2 RVA 0x223e710
void GameCore::Definition::Map::SetNumCitiesPolicyCostMod(int32 numCitiesPolicyCostMod) {
    this->m_NumCitiesPolicyCostMod = numCitiesPolicyCostMod;
}

// Linux XP2 RVA 0x223e720
void GameCore::Definition::Map::SetNumCitiesTechCostMod(int32 numCitiesTechCostMod) {
    this->m_NumCitiesTechCostMod = numCitiesTechCostMod;
}

// Linux XP2 RVA 0x223e730
void GameCore::Definition::Map::SetNumCitiesUnhealthPercent(int32 numCitiesUnhealthPercent) {
    this->m_NumCitiesUnhealthPercent = numCitiesUnhealthPercent;
}

// Linux XP2 RVA 0x223e740
void GameCore::Definition::Map::SetNumNaturalWonders(int32 numNaturalWonders) {
    this->m_NumNaturalWonders = numNaturalWonders;
}

// Linux XP2 RVA 0x223e750
void GameCore::Definition::Map::SetPlateValue(int32 plateValue) {
    this->m_PlateValue = plateValue;
}

// Linux XP2 RVA 0x223e760
void GameCore::Definition::Map::SetResearchPercent(int32 researchPercent) {
    this->m_ResearchPercent = researchPercent;
}

// Linux XP2 RVA 0x223e770
void GameCore::Definition::Map::SetTargetNumCities(int32 targetNumCities) {
    this->m_TargetNumCities = targetNumCities;
}

// Linux XP2 RVA 0x223e780
void GameCore::Definition::Map::SetTerrainGrainChange(int32 terrainGrainChange) {
    this->m_TerrainGrainChange = terrainGrainChange;
}

// Linux XP2 RVA 0x223e790
void GameCore::Definition::Map::SetUnitNameModifier(int32 unitNameModifier) {
    this->m_UnitNameModifier = unitNameModifier;
}

// Linux XP2 RVA 0x22998b0
int32 GameCore::Definition::Map::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22e40f0
void GameCore::Definition::Map::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22e4620
uint32 GameCore::Definition::Map::GetTypeHash() const {
    return m_MapSizeTypeHash;
}

// Linux XP2 RVA 0x295bcd0
uint32 GameCore::Definition::Map::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2973e20
uint32 GameCore::Definition::Map::GetMapSizeTypeHash() const {
    return m_MapSizeTypeHash;
}

// Linux XP2 RVA 0x2974b90
int32 GameCore::Definition::Map::GetGridWidth() const {
    return m_GridWidth;
}

// Linux XP2 RVA 0x2974ba0
int32 GameCore::Definition::Map::GetGridHeight() const {
    return m_GridHeight;
}

// Linux XP2 RVA 0x2d199c0
int32 GameCore::Definition::Map::GetContinents() const {
    return m_Continents;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201e50
void Map::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x2201eb0
void Map::SetMapSizeType(const char * mapSizeType) {
    if (mapSizeType) {
        m_MapSizeType = mapSizeType;
        m_MapSizeTypeHash = GameCore::Utilities::MakeHash(mapSizeType);
    } else {
        m_MapSizeType.Empty();
        m_MapSizeTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2201ef0
void Map::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x231cdd0
void Map::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ce00
const char * Map::GetTypeName() const {
    return m_MapSizeType.c_str();
}

// Linux XP2 RVA 0x2907330
const char * Map::GetMapSizeType() const {
    return m_MapSizeType.c_str();
}

// Linux XP2 RVA 0x295bce0
const char * Map::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x223e600
Map::Map() = default;

// Linux XP2 RVA 0x227dda0
// Linux XP2 RVA 0x227dde0
Map::~Map() = default;

// Linux XP2 RVA 0x29d4120
const Map_GreatPersonClassReferenceCollection & Map::GetGreatPersonClassesReference() const {
    return m_GreatPersonClassesReference;
}

// Linux XP2 RVA 0x2299b90
void Map::SetGreatPersonClassesReference(Map_GreatPersonClassReferenceCollection && greatPersonClassesReference) {
    m_GreatPersonClassesReference = std::move(greatPersonClassesReference);
}

} // namespace GameCore::Definition
