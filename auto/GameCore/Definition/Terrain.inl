#pragma once
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Terrain.inl"
#include "Database/IDatabaseQuery1.hpp"
namespace GameCore::Definition {
inline void Terrain::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline int32 Terrain::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Terrain::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void Terrain::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 Terrain::GetTypeHash() const {
    return m_TerrainTypeHash;
}
}
namespace GameCore::Definition {
inline const char * Terrain::GetTypeName() const {
    return m_TerrainType.c_str();
}
}
namespace GameCore::Definition {
inline int32 Terrain::GetAntiquityPriority() const {
    return m_AntiquityPriority;
}
}
namespace GameCore::Definition {
inline void Terrain::SetAntiquityPriority(int32 antiquityPriority) {
    m_AntiquityPriority = antiquityPriority;
}
}
namespace GameCore::Definition {
inline int32 Terrain::GetAppeal() const {
    return m_Appeal;
}
}
namespace GameCore::Definition {
inline void Terrain::SetAppeal(int32 appeal) {
    m_Appeal = appeal;
}
}
namespace GameCore::Definition {
inline int32 Terrain::GetDefenseModifier() const {
    return m_DefenseModifier;
}
}
namespace GameCore::Definition {
inline void Terrain::SetDefenseModifier(int32 defenseModifier) {
    m_DefenseModifier = defenseModifier;
}
}
namespace GameCore::Definition {
inline bool Terrain::IsHills() const {
    return m_Hills;
}
}
namespace GameCore::Definition {
inline void Terrain::SetIsHills(bool hills) {
    m_Hills = hills;
}
}
namespace GameCore::Definition {
inline bool Terrain::IsImpassable() const {
    return m_Impassable;
}
}
namespace GameCore::Definition {
inline void Terrain::SetIsImpassable(bool impassable) {
    m_Impassable = impassable;
}
}
namespace GameCore::Definition {
inline void Terrain::SetInfluenceCost(int32 influenceCost) {
    m_InfluenceCost = influenceCost;
}
}
namespace GameCore::Definition {
inline void Terrain::SetIsMountain(bool mountain) {
    m_Mountain = mountain;
}
}
namespace GameCore::Definition {
inline int32 Terrain::GetMovementCost() const {
    return m_MovementCost;
}
}
namespace GameCore::Definition {
inline void Terrain::SetMovementCost(int32 movementCost) {
    m_MovementCost = movementCost;
}
}
namespace GameCore::Definition {
inline const char * Terrain::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline void Terrain::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline bool Terrain::IsShallowWater() const {
    return m_ShallowWater;
}
}
namespace GameCore::Definition {
inline void Terrain::SetIsShallowWater(bool shallowWater) {
    m_ShallowWater = shallowWater;
}
}
namespace GameCore::Definition {
inline int32 Terrain::GetSightModifier() const {
    return m_SightModifier;
}
}
namespace GameCore::Definition {
inline void Terrain::SetSightModifier(int32 sightModifier) {
    m_SightModifier = sightModifier;
}
}
namespace GameCore::Definition {
inline int32 Terrain::GetSightThroughModifier() const {
    return m_SightThroughModifier;
}
}
namespace GameCore::Definition {
inline void Terrain::SetSightThroughModifier(int32 sightThroughModifier) {
    m_SightThroughModifier = sightThroughModifier;
}
}
namespace GameCore::Definition {
inline const char * Terrain::GetTerrainType() const {
    return m_TerrainType.c_str();
}
}
namespace GameCore::Definition {
inline uint32 Terrain::GetTerrainTypeHash() const {
    return m_TerrainTypeHash;
}
}
namespace GameCore::Definition {
inline bool Terrain::IsWater() const {
    return m_Water;
}
}
namespace GameCore::Definition {
inline void Terrain::SetIsWater(bool water) {
    m_Water = water;
}
}
namespace GameCore::Definition {
inline void Terrain::SetImprovementAdjacentTerrainCollection(Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection) {
    m_ImprovementAdjacentTerrainCollection = std::move(improvementAdjacentTerrainCollection);
}
}
namespace GameCore::Definition {
inline const Improvement_ValidTerrainReferenceCollection & Terrain::GetImprovementCollection() const {
    return m_ImprovementCollection;
}
}
namespace GameCore::Definition {
inline void Terrain::SetImprovementCollection(Improvement_ValidTerrainReferenceCollection && improvementCollection) {
    m_ImprovementCollection = std::move(improvementCollection);
}
}
namespace GameCore::Definition {
inline void Terrain::SetStartBiasTerrainCollection(StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    m_StartBiasTerrainCollection = std::move(startBiasTerrainCollection);
}
}
namespace GameCore::Definition {
inline void Terrain::SetTerrainClasses(TerrainClassReferenceCollection && terrainClasses) {
    m_TerrainClasses = std::move(terrainClasses);
}
}
namespace GameCore::Definition {
inline void Terrain::SetValidResources(ResourceReferenceCollection && validResources) {
    m_ValidResources = std::move(validResources);
}
}
