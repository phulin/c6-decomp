#include "GameCore/Definition/Adjacency_YieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e7550
void Adjacency_YieldChange::SetAdjacentDistrict(const char* adjacentDistrict) {
    if (adjacentDistrict) m_AdjacentDistrict = adjacentDistrict;
    else m_AdjacentDistrict.reset();
}

// Linux XP2 RVA 0x21e75b0
void Adjacency_YieldChange::SetAdjacentFeature(const char* adjacentFeature) {
    if (adjacentFeature) m_AdjacentFeature = adjacentFeature;
    else m_AdjacentFeature.reset();
}

// Linux XP2 RVA 0x21e7610
void Adjacency_YieldChange::SetAdjacentImprovement(const char* adjacentImprovement) {
    if (adjacentImprovement) m_AdjacentImprovement = adjacentImprovement;
    else m_AdjacentImprovement.reset();
}

// Linux XP2 RVA 0x21e7670
void Adjacency_YieldChange::SetAdjacentResourceClass(const char* adjacentResourceClass) {
    m_AdjacentResourceClass = adjacentResourceClass ? adjacentResourceClass : "";
}

// Linux XP2 RVA 0x21e7690
void Adjacency_YieldChange::SetAdjacentTerrain(const char* adjacentTerrain) {
    if (adjacentTerrain) m_AdjacentTerrain = adjacentTerrain;
    else m_AdjacentTerrain.reset();
}

// Linux XP2 RVA 0x21e76f0
void Adjacency_YieldChange::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21e7710
void Adjacency_YieldChange::SetID(const char* iD) {
    m_ID = iD ? iD : "";
}

// Linux XP2 RVA 0x21e7730
void Adjacency_YieldChange::SetObsoleteCivic(const char* obsoleteCivic) {
    if (obsoleteCivic) m_ObsoleteCivic = obsoleteCivic;
    else m_ObsoleteCivic.reset();
}

// Linux XP2 RVA 0x21e7790
void Adjacency_YieldChange::SetObsoleteTech(const char* obsoleteTech) {
    if (obsoleteTech) m_ObsoleteTech = obsoleteTech;
    else m_ObsoleteTech.reset();
}

// Linux XP2 RVA 0x21e7800
void Adjacency_YieldChange::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x21e7870
void Adjacency_YieldChange::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21e78e0
void Adjacency_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x221f9f0
Adjacency_YieldChange::Adjacency_YieldChange() = default;

// Linux XP2 RVA 0x221fba0
void Adjacency_YieldChange::SetDatabaseRowId(int32_t rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2278030
// Linux XP2 RVA 0x22780d0
Adjacency_YieldChange::~Adjacency_YieldChange() = default;

// Linux XP2 RVA 0x2281f40
int32_t Adjacency_YieldChange::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2281f60
void Adjacency_YieldChange::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    m_DistrictReference = districtReference;
}

// Linux XP2 RVA 0x231a970
void Adjacency_YieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

// Linux XP2 RVA 0x2a41420
const char* Adjacency_YieldChange::GetDescription() const {
    return m_Description.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22a6810
    void Adjacency_YieldChange::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x221fbb0
    void Adjacency_YieldChange::SetIsAdjacentNaturalWonder(bool adjacentNaturalWonder) { m_AdjacentNaturalWonder = adjacentNaturalWonder; }

    // Linux XP2 RVA 0x221fbd0
    void Adjacency_YieldChange::SetIsAdjacentResource(bool adjacentResource) { m_AdjacentResource = adjacentResource; }

    // Linux XP2 RVA 0x221fbf0
    void Adjacency_YieldChange::SetIsAdjacentRiver(bool adjacentRiver) { m_AdjacentRiver = adjacentRiver; }

    // Linux XP2 RVA 0x221fc10
    void Adjacency_YieldChange::SetIsAdjacentSeaResource(bool adjacentSeaResource) { m_AdjacentSeaResource = adjacentSeaResource; }

    // Linux XP2 RVA 0x221fc30
    void Adjacency_YieldChange::SetIsAdjacentWonder(bool adjacentWonder) { m_AdjacentWonder = adjacentWonder; }

    // Linux XP2 RVA 0x221fc50
    void Adjacency_YieldChange::SetIsOtherDistrictAdjacent(bool otherDistrictAdjacent) { m_OtherDistrictAdjacent = otherDistrictAdjacent; }

    // Linux XP2 RVA 0x221fc70
    void Adjacency_YieldChange::SetIsSelf(bool self) { m_Self = self; }

    // Linux XP2 RVA 0x221fc90
    void Adjacency_YieldChange::SetTilesRequired(std::int32_t tilesRequired) { m_TilesRequired = tilesRequired; }

    // Linux XP2 RVA 0x221fca0
    void Adjacency_YieldChange::SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }

    // Linux XP2 RVA 0x2281ff0
    void Adjacency_YieldChange::SetFeatureReference(const Feature* featureReference) { m_FeatureReference = featureReference; }

    // Linux XP2 RVA 0x2282080
    void Adjacency_YieldChange::SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }

    // Linux XP2 RVA 0x22820b0
    void Adjacency_YieldChange::SetObsoleteCivicReference(const Civic* obsoleteCivicReference) { m_ObsoleteCivicReference = obsoleteCivicReference; }

    // Linux XP2 RVA 0x22820e0
    void Adjacency_YieldChange::SetObsoleteTechReference(const Technology* obsoleteTechReference) { m_ObsoleteTechReference = obsoleteTechReference; }

    // Linux XP2 RVA 0x2282110
    void Adjacency_YieldChange::SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

    // Linux XP2 RVA 0x2282140
    void Adjacency_YieldChange::SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    // Linux XP2 RVA 0x22821d0
    void Adjacency_YieldChange::SetTerrainReference(const Terrain* terrainReference) { m_TerrainReference = terrainReference; }

    // Linux XP2 RVA 0x2282200
    void Adjacency_YieldChange::SetYieldTypeReference(const Yield* yieldTypeReference) { m_YieldTypeReference = yieldTypeReference; }

    // Linux XP2 RVA 0x2a41360
    [[nodiscard]] const char* Adjacency_YieldChange::GetAdjacentResourceClass() const { return m_AdjacentResourceClass.c_str(); }

    // Linux XP2 RVA 0x2a41400
    [[nodiscard]] const District* Adjacency_YieldChange::GetDistrictReference() const { return m_DistrictReference; }

    // Linux XP2 RVA 0x2a413d0
    [[nodiscard]] const Feature* Adjacency_YieldChange::GetFeatureReference() const { return m_FeatureReference; }

    // Linux XP2 RVA 0x2a414a0
    [[nodiscard]] const char* Adjacency_YieldChange::GetID() const { return m_ID.c_str(); }

    // Linux XP2 RVA 0x2a413e0
    [[nodiscard]] const Improvement* Adjacency_YieldChange::GetImprovementReference() const { return m_ImprovementReference; }

    // Linux XP2 RVA 0x2a41440
    [[nodiscard]] const Civic* Adjacency_YieldChange::GetObsoleteCivicReference() const { return m_ObsoleteCivicReference; }

    // Linux XP2 RVA 0x2a41460
    [[nodiscard]] const Technology* Adjacency_YieldChange::GetObsoleteTechReference() const { return m_ObsoleteTechReference; }

    // Linux XP2 RVA 0x2a41430
    [[nodiscard]] const Civic* Adjacency_YieldChange::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

    // Linux XP2 RVA 0x2a41450
    [[nodiscard]] const Technology* Adjacency_YieldChange::GetPrereqTechReference() const { return m_PrereqTechReference; }

    // Linux XP2 RVA 0x2a413f0
    [[nodiscard]] const Terrain* Adjacency_YieldChange::GetTerrainReference() const { return m_TerrainReference; }

    // Linux XP2 RVA 0x21d5e00
    [[nodiscard]] const Yield* Adjacency_YieldChange::GetYieldTypeReference() const { return m_YieldTypeReference; }

    // Linux XP2 RVA 0x2a413c0
    [[nodiscard]] bool Adjacency_YieldChange::IsAdjacentNaturalWonder() const { return m_AdjacentNaturalWonder; }

    // Linux XP2 RVA 0x2a41350
    [[nodiscard]] bool Adjacency_YieldChange::IsAdjacentResource() const { return m_AdjacentResource; }

    // Linux XP2 RVA 0x2a41330
    [[nodiscard]] bool Adjacency_YieldChange::IsAdjacentRiver() const { return m_AdjacentRiver; }

    // Linux XP2 RVA 0x2a41340
    [[nodiscard]] bool Adjacency_YieldChange::IsAdjacentSeaResource() const { return m_AdjacentSeaResource; }

    // Linux XP2 RVA 0x2a41370
    [[nodiscard]] bool Adjacency_YieldChange::IsAdjacentWonder() const { return m_AdjacentWonder; }

    // Linux XP2 RVA 0x2a41380
    [[nodiscard]] bool Adjacency_YieldChange::IsOtherDistrictAdjacent() const { return m_OtherDistrictAdjacent; }

    // Linux XP2 RVA 0x2a41320
    [[nodiscard]] bool Adjacency_YieldChange::IsSelf() const { return m_Self; }

    // Linux XP2 RVA 0x2a41410
    [[nodiscard]] std::int32_t Adjacency_YieldChange::GetTilesRequired() const { return m_TilesRequired; }

    // Linux XP2 RVA 0x2a41310
    [[nodiscard]] std::int32_t Adjacency_YieldChange::GetYieldChange() const { return m_YieldChange; }

}
