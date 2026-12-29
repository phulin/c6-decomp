#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Adjacency_YieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentNaturalWonder(bool adjacentNaturalWonder) {
    this->m_AdjacentNaturalWonder = adjacentNaturalWonder;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentResource(bool adjacentResource) {
    this->m_AdjacentResource = adjacentResource;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentRiver(bool adjacentRiver) {
    this->m_AdjacentRiver = adjacentRiver;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentSeaResource(bool adjacentSeaResource) {
    this->m_AdjacentSeaResource = adjacentSeaResource;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentWonder(bool adjacentWonder) {
    this->m_AdjacentWonder = adjacentWonder;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetIsOtherDistrictAdjacent(bool otherDistrictAdjacent) {
    this->m_OtherDistrictAdjacent = otherDistrictAdjacent;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetIsSelf(bool self) {
    this->m_Self = self;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetTilesRequired(int32 tilesRequired) {
    this->m_TilesRequired = tilesRequired;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline int32 GameCore::Definition::Adjacency_YieldChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Adjacency_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}
inline bool GameCore::Definition::Adjacency_YieldChange::IsSelf() const {
    return m_Self;
}
inline bool GameCore::Definition::Adjacency_YieldChange::IsAdjacentRiver() const {
    return m_AdjacentRiver;
}
inline bool GameCore::Definition::Adjacency_YieldChange::IsAdjacentSeaResource() const {
    return m_AdjacentSeaResource;
}
inline bool GameCore::Definition::Adjacency_YieldChange::IsAdjacentResource() const {
    return m_AdjacentResource;
}
inline bool GameCore::Definition::Adjacency_YieldChange::IsAdjacentWonder() const {
    return m_AdjacentWonder;
}
inline bool GameCore::Definition::Adjacency_YieldChange::IsOtherDistrictAdjacent() const {
    return m_OtherDistrictAdjacent;
}
inline bool GameCore::Definition::Adjacency_YieldChange::IsAdjacentNaturalWonder() const {
    return m_AdjacentNaturalWonder;
}
inline int32 GameCore::Definition::Adjacency_YieldChange::GetTilesRequired() const {
    return m_TilesRequired;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Adjacency_YieldChange::GetYieldTypeReference() const { return m_YieldTypeReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetAdjacentResourceClass(const char * adjacentResourceClass) {
    if (adjacentResourceClass) m_AdjacentResourceClass = adjacentResourceClass;
    else m_AdjacentResourceClass.Empty();
}
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetID(const char * iD) {
    if (iD) m_ID = iD;
    else m_ID.Empty();
}
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) m_YieldType = yieldType;
    else m_YieldType.Empty();
}
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    m_DistrictReference = districtReference;
}
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetFeatureReference(const GameCore::Definition::Feature * featureReference) { m_FeatureReference = featureReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetObsoleteCivicReference(const GameCore::Definition::Civic * obsoleteCivicReference) { m_ObsoleteCivicReference = obsoleteCivicReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetObsoleteTechReference(const GameCore::Definition::Technology * obsoleteTechReference) { m_ObsoleteTechReference = obsoleteTechReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) { m_TerrainReference = terrainReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetYieldTypeReference(const GameCore::Definition::Yield * yieldTypeReference) { m_YieldTypeReference = yieldTypeReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * Adjacency_YieldChange::GetAdjacentResourceClass() const { return m_AdjacentResourceClass.c_str(); }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Feature * Adjacency_YieldChange::GetFeatureReference() const { return m_FeatureReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Improvement * Adjacency_YieldChange::GetImprovementReference() const { return m_ImprovementReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Terrain * Adjacency_YieldChange::GetTerrainReference() const { return m_TerrainReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::District * Adjacency_YieldChange::GetDistrictReference() const { return m_DistrictReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Civic * Adjacency_YieldChange::GetPrereqCivicReference() const { return m_PrereqCivicReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Civic * Adjacency_YieldChange::GetObsoleteCivicReference() const { return m_ObsoleteCivicReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Technology * Adjacency_YieldChange::GetPrereqTechReference() const { return m_PrereqTechReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Technology * Adjacency_YieldChange::GetObsoleteTechReference() const { return m_ObsoleteTechReference; }
}
namespace GameCore::Definition {
inline const char * Adjacency_YieldChange::GetID() const { return m_ID.c_str(); }
}
namespace GameCore::Definition {
}
