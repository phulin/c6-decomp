#pragma once
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ResourceDistrictValue.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/ReligiousManager.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitCombatAnalyzer.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AdjacencyBonusTypes.hpp"
#include "GameCore/Cache/Map/CityPlots.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/AppealHousingChange.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_GreatPersonPoint.hpp"
#include "GameCore/Definition/Building_GreatWork.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_Adjacency.hpp"
#include "GameCore/Definition/District_GreatPersonPoint.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Definition/Government_XP2.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Adjacency.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitCapture.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/UnitUpgrade.hpp"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "Hex/GridPolicy_Base.hpp"
#include "RecycledIDContainer.hpp"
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
inline void Resource::SetResourceClassType(const char * resourceClassType) {
    if (resourceClassType) {
        m_ResourceClassType = resourceClassType;
        m_ResourceClassTypeHash = GameCore::Utilities::MakeHash(resourceClassType);
    } else {
        m_ResourceClassType.Empty();
        m_ResourceClassTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline const char * Resource::GetResourceType() const {
    return m_ResourceType.c_str();
}
}
namespace GameCore::Definition {
inline void Resource::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Empty();
        m_ResourceTypeHash = 0;
    }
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
