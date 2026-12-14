#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include "GameCore/Definition/references.hpp"

namespace GameCore::Definition {
class Map_GreatPersonClass;
class Map : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::int32_t m_DefaultPlayers{};
    std::int32_t m_EstimatedNumCities{};
    std::int32_t m_FeatureGrainChange{};
    std::int32_t m_FogTilesPerBarbarianCamp{};
    std::int32_t m_NumCitiesPolicyCostMod{};
    std::int32_t m_NumCitiesTechCostMod{};
    std::int32_t m_NumCitiesUnhealthPercent{};
    std::int32_t m_NumNaturalWonders{};
    std::int32_t m_PlateValue{};
    std::int32_t m_ResearchPercent{};
    std::int32_t m_TargetNumCities{};
    std::int32_t m_TerrainGrainChange{};
    std::int32_t m_UnitNameModifier{};

    // Linux XP2 RVA 0x22998b0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223e690
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e40f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x223e6a0
    void SetContinents(std::int32_t continents) { m_Continents = continents; }
    // Linux XP2 RVA 0x223e6b0
    void SetDefaultPlayers(std::int32_t defaultPlayers) { m_DefaultPlayers = defaultPlayers; }
    // Linux XP2 RVA 0x223e6c0
    void SetEstimatedNumCities(std::int32_t estimatedNumCities) { m_EstimatedNumCities = estimatedNumCities; }
    // Linux XP2 RVA 0x223e6d0
    void SetFeatureGrainChange(std::int32_t featureGrainChange) { m_FeatureGrainChange = featureGrainChange; }
    // Linux XP2 RVA 0x223e6e0
    void SetFogTilesPerBarbarianCamp(std::int32_t fogTilesPerBarbarianCamp) { m_FogTilesPerBarbarianCamp = fogTilesPerBarbarianCamp; }
    // Linux XP2 RVA 0x223e6f0
    void SetGridHeight(std::int32_t gridHeight) { m_GridHeight = gridHeight; }
    // Linux XP2 RVA 0x223e700
    void SetGridWidth(std::int32_t gridWidth) { m_GridWidth = gridWidth; }
    // Linux XP2 RVA 0x223e710
    void SetNumCitiesPolicyCostMod(std::int32_t numCitiesPolicyCostMod) { m_NumCitiesPolicyCostMod = numCitiesPolicyCostMod; }
    // Linux XP2 RVA 0x223e720
    void SetNumCitiesTechCostMod(std::int32_t numCitiesTechCostMod) { m_NumCitiesTechCostMod = numCitiesTechCostMod; }
    // Linux XP2 RVA 0x223e730
    void SetNumCitiesUnhealthPercent(std::int32_t numCitiesUnhealthPercent) { m_NumCitiesUnhealthPercent = numCitiesUnhealthPercent; }
    // Linux XP2 RVA 0x223e740
    void SetNumNaturalWonders(std::int32_t numNaturalWonders) { m_NumNaturalWonders = numNaturalWonders; }
    // Linux XP2 RVA 0x223e750
    void SetPlateValue(std::int32_t plateValue) { m_PlateValue = plateValue; }
    // Linux XP2 RVA 0x223e760
    void SetResearchPercent(std::int32_t researchPercent) { m_ResearchPercent = researchPercent; }
    // Linux XP2 RVA 0x223e770
    void SetTargetNumCities(std::int32_t targetNumCities) { m_TargetNumCities = targetNumCities; }
    // Linux XP2 RVA 0x223e780
    void SetTerrainGrainChange(std::int32_t terrainGrainChange) { m_TerrainGrainChange = terrainGrainChange; }
    // Linux XP2 RVA 0x223e790
    void SetUnitNameModifier(std::int32_t unitNameModifier) { m_UnitNameModifier = unitNameModifier; }
    // Linux XP2 RVA 0x2299b90
    void SetGreatPersonClassesReference(Map_GreatPersonClassReferenceCollection&& greatPersonClassesReference) { m_GreatPersonClassesReference = std::move(greatPersonClassesReference); }

    DefinitionReferenceCollection<Map_GreatPersonClass> m_GreatPersonClassesReference{};

    // Linux XP2 RVA 0x29d4120
    [[nodiscard]] const DefinitionReferenceCollection<Map_GreatPersonClass>& GetGreatPersonClassesReference() const { return m_GreatPersonClassesReference; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_MapSizeTypeHash{};
    std::int32_t m_Continents{};
    std::int32_t m_GridHeight{};
    std::int32_t m_GridWidth{};

    // Linux XP2 RVA 0x295bcd0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2d199c0
    [[nodiscard]] std::int32_t GetContinents() const { return m_Continents; }
    // Linux XP2 RVA 0x2974ba0
    [[nodiscard]] std::int32_t GetGridHeight() const { return m_GridHeight; }
    // Linux XP2 RVA 0x2974b90
    [[nodiscard]] std::int32_t GetGridWidth() const { return m_GridWidth; }
    // Linux XP2 RVA 0x2973e20
    [[nodiscard]] std::uint32_t GetMapSizeTypeHash() const { return m_MapSizeTypeHash; }
    // Linux XP2 RVA 0x22e4620
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_MapSizeTypeHash; }

    // XP2 declaration 0x2201e50
    void SetDescription(const char * description);
    // XP2 declaration 0x2201eb0
    void SetMapSizeType(const char * mapSizeType);
    // XP2 declaration 0x2201ef0
    void SetName(const char * name);
    // XP2 declaration 0x223e600
    static void Construct();
    // XP2 declaration 0x227dda0
    // XP2 declaration 0x227dde0
    void Destruct();
    // XP2 declaration 0x231cdd0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ce00
    const char * GetTypeName() const;
    // XP2 declaration 0x2907330
    const char * GetMapSizeType() const;
    // XP2 declaration 0x295bce0
    const char * GetName() const;
};
}
