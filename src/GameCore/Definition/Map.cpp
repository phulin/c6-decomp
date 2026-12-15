#include "GameCore/Definition/Map.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201e50
void Map::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x2201eb0
void Map::SetMapSizeType(const char* mapSizeType) {
    m_MapSizeType = mapSizeType ? mapSizeType : "";
    m_MapSizeTypeHash = mapSizeType ? GameCore::Utilities::MakeHash(mapSizeType) : 0;
}

// Linux XP2 RVA 0x2201ef0
void Map::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x223e600
Map::Map() = default;

// Linux XP2 RVA 0x227dda0
// Linux XP2 RVA 0x227dde0
Map::~Map() = default;

// Linux XP2 RVA 0x231cdd0
void Map::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ce00
const char* Map::GetTypeName() const {
    return m_MapSizeType.c_str();
}

// Linux XP2 RVA 0x2907330
const char* Map::GetMapSizeType() const {
    return m_MapSizeType.c_str();
}

// Linux XP2 RVA 0x295bce0
const char* Map::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22998b0
    [[nodiscard]] std::int32_t Map::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223e690
    void Map::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e40f0
    void Map::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x223e6a0
    void Map::SetContinents(std::int32_t continents) { m_Continents = continents; }

    // Linux XP2 RVA 0x223e6b0
    void Map::SetDefaultPlayers(std::int32_t defaultPlayers) { m_DefaultPlayers = defaultPlayers; }

    // Linux XP2 RVA 0x223e6c0
    void Map::SetEstimatedNumCities(std::int32_t estimatedNumCities) { m_EstimatedNumCities = estimatedNumCities; }

    // Linux XP2 RVA 0x223e6d0
    void Map::SetFeatureGrainChange(std::int32_t featureGrainChange) { m_FeatureGrainChange = featureGrainChange; }

    // Linux XP2 RVA 0x223e6e0
    void Map::SetFogTilesPerBarbarianCamp(std::int32_t fogTilesPerBarbarianCamp) { m_FogTilesPerBarbarianCamp = fogTilesPerBarbarianCamp; }

    // Linux XP2 RVA 0x223e6f0
    void Map::SetGridHeight(std::int32_t gridHeight) { m_GridHeight = gridHeight; }

    // Linux XP2 RVA 0x223e700
    void Map::SetGridWidth(std::int32_t gridWidth) { m_GridWidth = gridWidth; }

    // Linux XP2 RVA 0x223e710
    void Map::SetNumCitiesPolicyCostMod(std::int32_t numCitiesPolicyCostMod) { m_NumCitiesPolicyCostMod = numCitiesPolicyCostMod; }

    // Linux XP2 RVA 0x223e720
    void Map::SetNumCitiesTechCostMod(std::int32_t numCitiesTechCostMod) { m_NumCitiesTechCostMod = numCitiesTechCostMod; }

    // Linux XP2 RVA 0x223e730
    void Map::SetNumCitiesUnhealthPercent(std::int32_t numCitiesUnhealthPercent) { m_NumCitiesUnhealthPercent = numCitiesUnhealthPercent; }

    // Linux XP2 RVA 0x223e740
    void Map::SetNumNaturalWonders(std::int32_t numNaturalWonders) { m_NumNaturalWonders = numNaturalWonders; }

    // Linux XP2 RVA 0x223e750
    void Map::SetPlateValue(std::int32_t plateValue) { m_PlateValue = plateValue; }

    // Linux XP2 RVA 0x223e760
    void Map::SetResearchPercent(std::int32_t researchPercent) { m_ResearchPercent = researchPercent; }

    // Linux XP2 RVA 0x223e770
    void Map::SetTargetNumCities(std::int32_t targetNumCities) { m_TargetNumCities = targetNumCities; }

    // Linux XP2 RVA 0x223e780
    void Map::SetTerrainGrainChange(std::int32_t terrainGrainChange) { m_TerrainGrainChange = terrainGrainChange; }

    // Linux XP2 RVA 0x223e790
    void Map::SetUnitNameModifier(std::int32_t unitNameModifier) { m_UnitNameModifier = unitNameModifier; }

    // Linux XP2 RVA 0x2299b90
    void Map::SetGreatPersonClassesReference(Map_GreatPersonClassReferenceCollection&& greatPersonClassesReference) { m_GreatPersonClassesReference = std::move(greatPersonClassesReference); }

    // Linux XP2 RVA 0x29d4120
    [[nodiscard]] const DefinitionReferenceCollection<Map_GreatPersonClass>& Map::GetGreatPersonClassesReference() const { return m_GreatPersonClassesReference; }

    // Linux XP2 RVA 0x295bcd0
    [[nodiscard]] std::uint32_t Map::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2d199c0
    [[nodiscard]] std::int32_t Map::GetContinents() const { return m_Continents; }

    // Linux XP2 RVA 0x2974ba0
    [[nodiscard]] std::int32_t Map::GetGridHeight() const { return m_GridHeight; }

    // Linux XP2 RVA 0x2974b90
    [[nodiscard]] std::int32_t Map::GetGridWidth() const { return m_GridWidth; }

    // Linux XP2 RVA 0x2973e20
    [[nodiscard]] std::uint32_t Map::GetMapSizeTypeHash() const { return m_MapSizeTypeHash; }

    // Linux XP2 RVA 0x22e4620
    [[nodiscard]] std::uint32_t Map::GetTypeHash() const { return m_MapSizeTypeHash; }

}
