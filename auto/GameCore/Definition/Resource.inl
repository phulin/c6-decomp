#pragma once
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline void Resource::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline int32 Resource::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Resource::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void Resource::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline const char * Resource::GetTypeName() const {
    return m_ResourceType.c_str();
}
}
namespace GameCore::Definition {
inline bool Resource::IsAdjacentToLand() const {
    return m_AdjacentToLand;
}
}
namespace GameCore::Definition {
inline void Resource::SetIsAdjacentToLand(bool adjacentToLand) {
    m_AdjacentToLand = adjacentToLand;
}
}
namespace GameCore::Definition {
inline void Resource::SetIsClumped(bool clumped) {
    m_Clumped = clumped;
}
}
namespace GameCore::Definition {
inline int32 Resource::GetFrequency() const {
    return m_Frequency;
}
}
namespace GameCore::Definition {
inline void Resource::SetFrequency(int32 frequency) {
    m_Frequency = frequency;
}
}
namespace GameCore::Definition {
inline int32 Resource::GetHappiness() const {
    return m_Happiness;
}
}
namespace GameCore::Definition {
inline void Resource::SetHappiness(int32 happiness) {
    m_Happiness = happiness;
}
}
namespace GameCore::Definition {
inline bool Resource::IsLakeEligible() const {
    return m_LakeEligible;
}
}
namespace GameCore::Definition {
inline void Resource::SetIsLakeEligible(bool lakeEligible) {
    m_LakeEligible = lakeEligible;
}
}
namespace GameCore::Definition {
inline const char * Resource::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline void Resource::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline bool Resource::IsNoRiver() const {
    return m_NoRiver;
}
}
namespace GameCore::Definition {
inline void Resource::SetIsNoRiver(bool noRiver) {
    m_NoRiver = noRiver;
}
}
namespace GameCore::Definition {
inline const char * Resource::GetPeakEra() const {
    return m_PeakEra.c_str();
}
}
namespace GameCore::Definition {
inline void Resource::SetPeakEra(const char * peakEra) {
    if (peakEra) m_PeakEra = peakEra;
    else m_PeakEra.Empty();
}
}
namespace GameCore::Definition {
inline const char * Resource::GetPrereqCivic() const {
    return m_PrereqCivic.IsValid() ? m_PrereqCivic.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * Resource::GetPrereqTech() const {
    return m_PrereqTech.IsValid() ? m_PrereqTech.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline bool Resource::IsRequiresRiver() const {
    return m_RequiresRiver;
}
}
namespace GameCore::Definition {
inline void Resource::SetIsRequiresRiver(bool requiresRiver) {
    m_RequiresRiver = requiresRiver;
}
}
namespace GameCore::Definition {
inline const char * Resource::GetResourceClassType() const {
    return m_ResourceClassType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Resource::GetResourceType() const {
    return m_ResourceType.c_str();
}
}
namespace GameCore::Definition {
inline void Resource::SetRevealedEra(int32 revealedEra) {
    m_RevealedEra = revealedEra;
}
}
namespace GameCore::Definition {
inline int32 Resource::GetSeaFrequency() const {
    return m_SeaFrequency;
}
}
namespace GameCore::Definition {
inline void Resource::SetSeaFrequency(int32 seaFrequency) {
    m_SeaFrequency = seaFrequency;
}
}
namespace GameCore::Definition {
inline void Resource::SetHarvests(Resource_HarvestReferenceCollection && harvests) {
    m_Harvests = std::move(harvests);
}
}
namespace GameCore::Definition {
inline void Resource::SetImprovementAdjacentResourceCollection(Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection) {
    m_ImprovementAdjacentResourceCollection = std::move(improvementAdjacentResourceCollection);
}
}
namespace GameCore::Definition {
inline void Resource::SetImprovementCollection(Improvement_ValidResourceReferenceCollection && improvementCollection) {
    m_ImprovementCollection = std::move(improvementCollection);
}
}
namespace GameCore::Definition {
inline const Civic * Resource::GetPrereqCivicReference() const {
    return m_PrereqCivicReference;
}
}
namespace GameCore::Definition {
inline void Resource::SetPrereqCivicReference(const Civic * prereqCivicReference) {
    m_PrereqCivicReference = prereqCivicReference;
}
}
namespace GameCore::Definition {
inline const Technology * Resource::GetPrereqTechReference() const {
    return m_PrereqTechReference;
}
}
namespace GameCore::Definition {
inline void Resource::SetPrereqTechReference(const Technology * prereqTechReference) {
    m_PrereqTechReference = prereqTechReference;
}
}
namespace GameCore::Definition {
inline const ProjectReferenceCollection & Resource::GetResourceProjectCollection() const {
    return m_ResourceProjectCollection;
}
}
namespace GameCore::Definition {
inline void Resource::SetResourceProjectCollection(ProjectReferenceCollection && resourceProjectCollection) {
    m_ResourceProjectCollection = std::move(resourceProjectCollection);
}
}
namespace GameCore::Definition {
inline void Resource::SetStartBiasResourceCollection(StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    m_StartBiasResourceCollection = std::move(startBiasResourceCollection);
}
}
namespace GameCore::Definition {
inline void Resource::SetStrategicUnitCollection(UnitReferenceCollection && strategicUnitCollection) {
    m_StrategicUnitCollection = std::move(strategicUnitCollection);
}
}
namespace GameCore::Definition {
inline void Resource::SetTradeRouteYieldChanges(Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    m_TradeRouteYieldChanges = std::move(tradeRouteYieldChanges);
}
}
namespace GameCore::Definition {
inline const TerrainReferenceCollection & Resource::GetValidTerrains() const {
    return m_ValidTerrains;
}
}
namespace GameCore::Definition {
inline void Resource::SetValidTerrains(TerrainReferenceCollection && validTerrains) {
    m_ValidTerrains = std::move(validTerrains);
}
}
namespace GameCore::Definition {
inline const Resource_YieldChangeReferenceCollection & Resource::GetYieldChangeCollection() const {
    return m_YieldChangeCollection;
}
}
namespace GameCore::Definition {
inline void Resource::SetYieldChangeCollection(Resource_YieldChangeReferenceCollection && yieldChangeCollection) {
    m_YieldChangeCollection = std::move(yieldChangeCollection);
}
}
