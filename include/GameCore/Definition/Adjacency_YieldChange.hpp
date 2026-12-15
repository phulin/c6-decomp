#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Adjacency_YieldChange : public IProperties {

public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_TilesRequired{};
    std::int32_t m_YieldChange{};
    std::string m_AdjacentResourceClass{};
    std::string m_Description{};
    std::string m_ID{};
    std::string m_YieldType{};
    std::optional<std::string> m_AdjacentDistrict{};
    std::optional<std::string> m_AdjacentFeature{};
    std::optional<std::string> m_AdjacentImprovement{};
    std::optional<std::string> m_AdjacentTerrain{};
    std::optional<std::string> m_ObsoleteCivic{};
    std::optional<std::string> m_ObsoleteTech{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    bool m_AdjacentNaturalWonder{};
    bool m_AdjacentResource{};
    bool m_AdjacentRiver{};
    bool m_AdjacentSeaResource{};
    bool m_AdjacentWonder{};
    bool m_OtherDistrictAdjacent{};
    bool m_Self{};
    const District* m_DistrictReference{};
    const Feature* m_FeatureReference{};
    const Improvement* m_ImprovementReference{};
    const Civic* m_ObsoleteCivicReference{};
    const Technology* m_ObsoleteTechReference{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};
    const Terrain* m_TerrainReference{};
    const Yield* m_YieldTypeReference{};

    void SetCollectionIndex(std::uint32_t index);
    void SetIsAdjacentNaturalWonder(bool adjacentNaturalWonder);
    void SetIsAdjacentResource(bool adjacentResource);
    void SetIsAdjacentRiver(bool adjacentRiver);
    void SetIsAdjacentSeaResource(bool adjacentSeaResource);
    void SetIsAdjacentWonder(bool adjacentWonder);
    void SetIsOtherDistrictAdjacent(bool otherDistrictAdjacent);
    void SetIsSelf(bool self);
    void SetTilesRequired(std::int32_t tilesRequired);
    void SetYieldChange(std::int32_t yieldChange);
    void SetFeatureReference(const Feature* featureReference);
    void SetImprovementReference(const Improvement* improvementReference);
    void SetObsoleteCivicReference(const Civic* obsoleteCivicReference);
    void SetObsoleteTechReference(const Technology* obsoleteTechReference);
    void SetPrereqCivicReference(const Civic* prereqCivicReference);
    void SetPrereqTechReference(const Technology* prereqTechReference);
    void SetTerrainReference(const Terrain* terrainReference);
    void SetYieldTypeReference(const Yield* yieldTypeReference);

    [[nodiscard]] const char* GetAdjacentResourceClass() const;
    [[nodiscard]] const District* GetDistrictReference() const;
    [[nodiscard]] const Feature* GetFeatureReference() const;
    [[nodiscard]] const char* GetID() const;
    [[nodiscard]] const Improvement* GetImprovementReference() const;
    [[nodiscard]] const Civic* GetObsoleteCivicReference() const;
    [[nodiscard]] const Technology* GetObsoleteTechReference() const;
    [[nodiscard]] const Civic* GetPrereqCivicReference() const;
    [[nodiscard]] const Technology* GetPrereqTechReference() const;
    [[nodiscard]] const Terrain* GetTerrainReference() const;
    [[nodiscard]] const Yield* GetYieldTypeReference() const;
    [[nodiscard]] bool IsAdjacentNaturalWonder() const;
    [[nodiscard]] bool IsAdjacentResource() const;
    [[nodiscard]] bool IsAdjacentRiver() const;
    [[nodiscard]] bool IsAdjacentSeaResource() const;
    [[nodiscard]] bool IsAdjacentWonder() const;
    [[nodiscard]] bool IsOtherDistrictAdjacent() const;
    [[nodiscard]] bool IsSelf() const;

    [[nodiscard]] std::int32_t GetTilesRequired() const;
    [[nodiscard]] std::int32_t GetYieldChange() const;

    void SetAdjacentDistrict(const char * adjacentDistrict);
    void SetAdjacentFeature(const char * adjacentFeature);
    void SetAdjacentImprovement(const char * adjacentImprovement);
    void SetAdjacentResourceClass(const char * adjacentResourceClass);
    void SetAdjacentTerrain(const char * adjacentTerrain);
    void SetDescription(const char * description);
    void SetID(const char * iD);
    void SetObsoleteCivic(const char * obsoleteCivic);
    void SetObsoleteTech(const char * obsoleteTech);
    void SetPrereqCivic(const char * prereqCivic);
    void SetPrereqTech(const char * prereqTech);
    void SetYieldType(const char * yieldType);
    Adjacency_YieldChange();
    void SetDatabaseRowId(int32_t rowId);
    ~Adjacency_YieldChange() override;
    int32_t GetDatabaseRowId() const;
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    const char * GetDescription() const;
};
}
