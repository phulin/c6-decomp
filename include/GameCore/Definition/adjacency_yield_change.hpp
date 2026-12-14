#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Adjacency_YieldChange : public IProperties {
    std::int32_t m_DatabaseRowId{};

public:
    std::optional<std::string> m_AdjacentDistrict{};
    std::optional<std::string> m_AdjacentFeature{};
    std::optional<std::string> m_AdjacentImprovement{};
    std::optional<std::string> m_AdjacentTerrain{};
    std::string m_Description{};
    std::optional<std::string> m_ObsoleteCivic{};
    std::optional<std::string> m_ObsoleteTech{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    std::string m_YieldType{};

    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x22a6810
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x221fbb0
    void SetIsAdjacentNaturalWonder(bool adjacentNaturalWonder) { m_AdjacentNaturalWonder = adjacentNaturalWonder; }
    // Linux XP2 RVA 0x221fbd0
    void SetIsAdjacentResource(bool adjacentResource) { m_AdjacentResource = adjacentResource; }
    // Linux XP2 RVA 0x221fbf0
    void SetIsAdjacentRiver(bool adjacentRiver) { m_AdjacentRiver = adjacentRiver; }
    // Linux XP2 RVA 0x221fc10
    void SetIsAdjacentSeaResource(bool adjacentSeaResource) { m_AdjacentSeaResource = adjacentSeaResource; }
    // Linux XP2 RVA 0x221fc30
    void SetIsAdjacentWonder(bool adjacentWonder) { m_AdjacentWonder = adjacentWonder; }
    // Linux XP2 RVA 0x221fc50
    void SetIsOtherDistrictAdjacent(bool otherDistrictAdjacent) { m_OtherDistrictAdjacent = otherDistrictAdjacent; }
    // Linux XP2 RVA 0x221fc70
    void SetIsSelf(bool self) { m_Self = self; }
    // Linux XP2 RVA 0x221fc90
    void SetTilesRequired(std::int32_t tilesRequired) { m_TilesRequired = tilesRequired; }
    // Linux XP2 RVA 0x221fca0
    void SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }
    // Linux XP2 RVA 0x2281ff0
    void SetFeatureReference(const Feature* featureReference) { m_FeatureReference = featureReference; }
    // Linux XP2 RVA 0x2282080
    void SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }
    // Linux XP2 RVA 0x22820b0
    void SetObsoleteCivicReference(const Civic* obsoleteCivicReference) { m_ObsoleteCivicReference = obsoleteCivicReference; }
    // Linux XP2 RVA 0x22820e0
    void SetObsoleteTechReference(const Technology* obsoleteTechReference) { m_ObsoleteTechReference = obsoleteTechReference; }
    // Linux XP2 RVA 0x2282110
    void SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
    // Linux XP2 RVA 0x2282140
    void SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
    // Linux XP2 RVA 0x22821d0
    void SetTerrainReference(const Terrain* terrainReference) { m_TerrainReference = terrainReference; }
    // Linux XP2 RVA 0x2282200
    void SetYieldTypeReference(const Yield* yieldTypeReference) { m_YieldTypeReference = yieldTypeReference; }

    std::string m_AdjacentResourceClass{};
    std::string m_ID{};
    bool m_Self{};
    bool m_AdjacentRiver{};
    bool m_AdjacentSeaResource{};
    bool m_AdjacentResource{};
    bool m_AdjacentWonder{};
    bool m_OtherDistrictAdjacent{};
    bool m_AdjacentNaturalWonder{};
    const District* m_DistrictReference{};
    const Feature* m_FeatureReference{};
    const Improvement* m_ImprovementReference{};
    const Civic* m_ObsoleteCivicReference{};
    const Technology* m_ObsoleteTechReference{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};
    const Terrain* m_TerrainReference{};
    const Yield* m_YieldTypeReference{};

    // Linux XP2 RVA 0x2a41360
    [[nodiscard]] const char* GetAdjacentResourceClass() const { return m_AdjacentResourceClass.c_str(); }
    // Linux XP2 RVA 0x2a41400
    [[nodiscard]] const District* GetDistrictReference() const { return m_DistrictReference; }
    // Linux XP2 RVA 0x2a413d0
    [[nodiscard]] const Feature* GetFeatureReference() const { return m_FeatureReference; }
    // Linux XP2 RVA 0x2a414a0
    [[nodiscard]] const char* GetID() const { return m_ID.c_str(); }
    // Linux XP2 RVA 0x2a413e0
    [[nodiscard]] const Improvement* GetImprovementReference() const { return m_ImprovementReference; }
    // Linux XP2 RVA 0x2a41440
    [[nodiscard]] const Civic* GetObsoleteCivicReference() const { return m_ObsoleteCivicReference; }
    // Linux XP2 RVA 0x2a41460
    [[nodiscard]] const Technology* GetObsoleteTechReference() const { return m_ObsoleteTechReference; }
    // Linux XP2 RVA 0x2a41430
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x2a41450
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x2a413f0
    [[nodiscard]] const Terrain* GetTerrainReference() const { return m_TerrainReference; }
    // Linux XP2 RVA 0x21d5e00
    [[nodiscard]] const Yield* GetYieldTypeReference() const { return m_YieldTypeReference; }
    // Linux XP2 RVA 0x2a413c0
    [[nodiscard]] bool IsAdjacentNaturalWonder() const { return m_AdjacentNaturalWonder; }
    // Linux XP2 RVA 0x2a41350
    [[nodiscard]] bool IsAdjacentResource() const { return m_AdjacentResource; }
    // Linux XP2 RVA 0x2a41330
    [[nodiscard]] bool IsAdjacentRiver() const { return m_AdjacentRiver; }
    // Linux XP2 RVA 0x2a41340
    [[nodiscard]] bool IsAdjacentSeaResource() const { return m_AdjacentSeaResource; }
    // Linux XP2 RVA 0x2a41370
    [[nodiscard]] bool IsAdjacentWonder() const { return m_AdjacentWonder; }
    // Linux XP2 RVA 0x2a41380
    [[nodiscard]] bool IsOtherDistrictAdjacent() const { return m_OtherDistrictAdjacent; }
    // Linux XP2 RVA 0x2a41320
    [[nodiscard]] bool IsSelf() const { return m_Self; }

    std::int32_t m_TilesRequired{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2a41410
    [[nodiscard]] std::int32_t GetTilesRequired() const { return m_TilesRequired; }
    // Linux XP2 RVA 0x2a41310
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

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
    // XP2 declaration 0x221f9f0
    static void Construct();
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2278030
    // XP2 declaration 0x22780d0
    void Destruct();
    int32_t GetDatabaseRowId() const;
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x231a970
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    const char * GetDescription() const;
};
}
