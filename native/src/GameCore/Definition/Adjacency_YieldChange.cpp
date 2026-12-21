#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"

// Linux XP2 RVA 0x221fba0
void GameCore::Definition::Adjacency_YieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x221fbb0
void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentNaturalWonder(bool adjacentNaturalWonder) {
    this->m_AdjacentNaturalWonder = adjacentNaturalWonder;
}

// Linux XP2 RVA 0x221fbd0
void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentResource(bool adjacentResource) {
    this->m_AdjacentResource = adjacentResource;
}

// Linux XP2 RVA 0x221fbf0
void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentRiver(bool adjacentRiver) {
    this->m_AdjacentRiver = adjacentRiver;
}

// Linux XP2 RVA 0x221fc10
void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentSeaResource(bool adjacentSeaResource) {
    this->m_AdjacentSeaResource = adjacentSeaResource;
}

// Linux XP2 RVA 0x221fc30
void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentWonder(bool adjacentWonder) {
    this->m_AdjacentWonder = adjacentWonder;
}

// Linux XP2 RVA 0x221fc50
void GameCore::Definition::Adjacency_YieldChange::SetIsOtherDistrictAdjacent(bool otherDistrictAdjacent) {
    this->m_OtherDistrictAdjacent = otherDistrictAdjacent;
}

// Linux XP2 RVA 0x221fc70
void GameCore::Definition::Adjacency_YieldChange::SetIsSelf(bool self) {
    this->m_Self = self;
}

// Linux XP2 RVA 0x221fc90
void GameCore::Definition::Adjacency_YieldChange::SetTilesRequired(int32 tilesRequired) {
    this->m_TilesRequired = tilesRequired;
}

// Linux XP2 RVA 0x221fca0
void GameCore::Definition::Adjacency_YieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}

// Linux XP2 RVA 0x2281f40
int32 GameCore::Definition::Adjacency_YieldChange::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22a6810
void GameCore::Definition::Adjacency_YieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2a41310
int32 GameCore::Definition::Adjacency_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}

// Linux XP2 RVA 0x2a41320
bool GameCore::Definition::Adjacency_YieldChange::IsSelf() const {
    return m_Self;
}

// Linux XP2 RVA 0x2a41330
bool GameCore::Definition::Adjacency_YieldChange::IsAdjacentRiver() const {
    return m_AdjacentRiver;
}

// Linux XP2 RVA 0x2a41340
bool GameCore::Definition::Adjacency_YieldChange::IsAdjacentSeaResource() const {
    return m_AdjacentSeaResource;
}

// Linux XP2 RVA 0x2a41350
bool GameCore::Definition::Adjacency_YieldChange::IsAdjacentResource() const {
    return m_AdjacentResource;
}

// Linux XP2 RVA 0x2a41370
bool GameCore::Definition::Adjacency_YieldChange::IsAdjacentWonder() const {
    return m_AdjacentWonder;
}

// Linux XP2 RVA 0x2a41380
bool GameCore::Definition::Adjacency_YieldChange::IsOtherDistrictAdjacent() const {
    return m_OtherDistrictAdjacent;
}

// Linux XP2 RVA 0x2a413c0
bool GameCore::Definition::Adjacency_YieldChange::IsAdjacentNaturalWonder() const {
    return m_AdjacentNaturalWonder;
}

// Linux XP2 RVA 0x2a41410
int32 GameCore::Definition::Adjacency_YieldChange::GetTilesRequired() const {
    return m_TilesRequired;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5e00
const GameCore::Definition::Yield * Adjacency_YieldChange::GetYieldTypeReference() const { return m_YieldTypeReference; }

// Linux XP2 RVA 0x21e7550
void Adjacency_YieldChange::SetAdjacentDistrict(const char * adjacentDistrict) {
    if (adjacentDistrict) m_AdjacentDistrict = adjacentDistrict;
    else m_AdjacentDistrict.Clear();
}

// Linux XP2 RVA 0x21e75b0
void Adjacency_YieldChange::SetAdjacentFeature(const char * adjacentFeature) {
    if (adjacentFeature) m_AdjacentFeature = adjacentFeature;
    else m_AdjacentFeature.Clear();
}

// Linux XP2 RVA 0x21e7610
void Adjacency_YieldChange::SetAdjacentImprovement(const char * adjacentImprovement) {
    if (adjacentImprovement) m_AdjacentImprovement = adjacentImprovement;
    else m_AdjacentImprovement.Clear();
}

// Linux XP2 RVA 0x21e7670
void Adjacency_YieldChange::SetAdjacentResourceClass(const char * adjacentResourceClass) {
    if (adjacentResourceClass) m_AdjacentResourceClass = adjacentResourceClass;
    else m_AdjacentResourceClass.Empty();
}

// Linux XP2 RVA 0x21e7690
void Adjacency_YieldChange::SetAdjacentTerrain(const char * adjacentTerrain) {
    if (adjacentTerrain) m_AdjacentTerrain = adjacentTerrain;
    else m_AdjacentTerrain.Clear();
}

// Linux XP2 RVA 0x21e76f0
void Adjacency_YieldChange::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}

// Linux XP2 RVA 0x21e7710
void Adjacency_YieldChange::SetID(const char * iD) {
    if (iD) m_ID = iD;
    else m_ID.Empty();
}

// Linux XP2 RVA 0x21e7730
void Adjacency_YieldChange::SetObsoleteCivic(const char * obsoleteCivic) {
    if (obsoleteCivic) m_ObsoleteCivic = obsoleteCivic;
    else m_ObsoleteCivic.Clear();
}

// Linux XP2 RVA 0x21e7790
void Adjacency_YieldChange::SetObsoleteTech(const char * obsoleteTech) {
    if (obsoleteTech) m_ObsoleteTech = obsoleteTech;
    else m_ObsoleteTech.Clear();
}

// Linux XP2 RVA 0x21e7800
void Adjacency_YieldChange::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x21e7870
void Adjacency_YieldChange::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x21e78e0
void Adjacency_YieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) m_YieldType = yieldType;
    else m_YieldType.Empty();
}

// Linux XP2 RVA 0x2281f60
void Adjacency_YieldChange::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    m_DistrictReference = districtReference;
}

// Linux XP2 RVA 0x2281ff0
void Adjacency_YieldChange::SetFeatureReference(const GameCore::Definition::Feature * featureReference) { m_FeatureReference = featureReference; }

// Linux XP2 RVA 0x2282080
void Adjacency_YieldChange::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }

// Linux XP2 RVA 0x22820b0
void Adjacency_YieldChange::SetObsoleteCivicReference(const GameCore::Definition::Civic * obsoleteCivicReference) { m_ObsoleteCivicReference = obsoleteCivicReference; }

// Linux XP2 RVA 0x22820e0
void Adjacency_YieldChange::SetObsoleteTechReference(const GameCore::Definition::Technology * obsoleteTechReference) { m_ObsoleteTechReference = obsoleteTechReference; }

// Linux XP2 RVA 0x2282110
void Adjacency_YieldChange::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

// Linux XP2 RVA 0x2282140
void Adjacency_YieldChange::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

// Linux XP2 RVA 0x22821d0
void Adjacency_YieldChange::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) { m_TerrainReference = terrainReference; }

// Linux XP2 RVA 0x2282200
void Adjacency_YieldChange::SetYieldTypeReference(const GameCore::Definition::Yield * yieldTypeReference) { m_YieldTypeReference = yieldTypeReference; }

// Linux XP2 RVA 0x231a970
void Adjacency_YieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2a41360
const char * Adjacency_YieldChange::GetAdjacentResourceClass() const { return m_AdjacentResourceClass.c_str(); }

// Linux XP2 RVA 0x2a413d0
const GameCore::Definition::Feature * Adjacency_YieldChange::GetFeatureReference() const { return m_FeatureReference; }

// Linux XP2 RVA 0x2a413e0
const GameCore::Definition::Improvement * Adjacency_YieldChange::GetImprovementReference() const { return m_ImprovementReference; }

// Linux XP2 RVA 0x2a413f0
const GameCore::Definition::Terrain * Adjacency_YieldChange::GetTerrainReference() const { return m_TerrainReference; }

// Linux XP2 RVA 0x2a41400
const GameCore::Definition::District * Adjacency_YieldChange::GetDistrictReference() const { return m_DistrictReference; }

// Linux XP2 RVA 0x2a41420
const char * Adjacency_YieldChange::GetDescription() const {
    return m_Description.c_str();
}

// Linux XP2 RVA 0x2a41430
const GameCore::Definition::Civic * Adjacency_YieldChange::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

// Linux XP2 RVA 0x2a41440
const GameCore::Definition::Civic * Adjacency_YieldChange::GetObsoleteCivicReference() const { return m_ObsoleteCivicReference; }

// Linux XP2 RVA 0x2a41450
const GameCore::Definition::Technology * Adjacency_YieldChange::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x2a41460
const GameCore::Definition::Technology * Adjacency_YieldChange::GetObsoleteTechReference() const { return m_ObsoleteTechReference; }

// Linux XP2 RVA 0x2a414a0
const char * Adjacency_YieldChange::GetID() const { return m_ID.c_str(); }

// Linux XP2 RVA 0x221f9f0
Adjacency_YieldChange::Adjacency_YieldChange() = default;

// Linux XP2 RVA 0x2278030
// Linux XP2 RVA 0x22780d0
Adjacency_YieldChange::~Adjacency_YieldChange() = default;

} // namespace GameCore::Definition
