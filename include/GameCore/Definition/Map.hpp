#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include "GameCore/Definition/References.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Map_GreatPersonClass;
class Map : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_MapSizeTypeHash{};
    std::int32_t m_Continents{};
    std::int32_t m_DefaultPlayers{};
    std::int32_t m_EstimatedNumCities{};
    std::int32_t m_FeatureGrainChange{};
    std::int32_t m_FogTilesPerBarbarianCamp{};
    std::int32_t m_GridHeight{};
    std::int32_t m_GridWidth{};
    std::int32_t m_NumCitiesPolicyCostMod{};
    std::int32_t m_NumCitiesTechCostMod{};
    std::int32_t m_NumCitiesUnhealthPercent{};
    std::int32_t m_NumNaturalWonders{};
    std::int32_t m_PlateValue{};
    std::int32_t m_ResearchPercent{};
    std::int32_t m_TargetNumCities{};
    std::int32_t m_TerrainGrainChange{};
    std::int32_t m_UnitNameModifier{};
    std::string m_MapSizeType{};
    std::string m_Name{};
    std::optional<std::string> m_Description{};
    DefinitionReferenceCollection<Map_GreatPersonClass> m_GreatPersonClassesReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetContinents(std::int32_t continents);
    void SetDefaultPlayers(std::int32_t defaultPlayers);
    void SetEstimatedNumCities(std::int32_t estimatedNumCities);
    void SetFeatureGrainChange(std::int32_t featureGrainChange);
    void SetFogTilesPerBarbarianCamp(std::int32_t fogTilesPerBarbarianCamp);
    void SetGridHeight(std::int32_t gridHeight);
    void SetGridWidth(std::int32_t gridWidth);
    void SetNumCitiesPolicyCostMod(std::int32_t numCitiesPolicyCostMod);
    void SetNumCitiesTechCostMod(std::int32_t numCitiesTechCostMod);
    void SetNumCitiesUnhealthPercent(std::int32_t numCitiesUnhealthPercent);
    void SetNumNaturalWonders(std::int32_t numNaturalWonders);
    void SetPlateValue(std::int32_t plateValue);
    void SetResearchPercent(std::int32_t researchPercent);
    void SetTargetNumCities(std::int32_t targetNumCities);
    void SetTerrainGrainChange(std::int32_t terrainGrainChange);
    void SetUnitNameModifier(std::int32_t unitNameModifier);
    void SetGreatPersonClassesReference(Map_GreatPersonClassReferenceCollection&& greatPersonClassesReference);

    [[nodiscard]] const DefinitionReferenceCollection<Map_GreatPersonClass>& GetGreatPersonClassesReference() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::int32_t GetContinents() const;
    [[nodiscard]] std::int32_t GetGridHeight() const;
    [[nodiscard]] std::int32_t GetGridWidth() const;
    [[nodiscard]] std::uint32_t GetMapSizeTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetDescription(const char * description);
    void SetMapSizeType(const char * mapSizeType);
    void SetName(const char * name);
    Map();
    ~Map() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetMapSizeType() const;
    const char * GetName() const;
};
}
