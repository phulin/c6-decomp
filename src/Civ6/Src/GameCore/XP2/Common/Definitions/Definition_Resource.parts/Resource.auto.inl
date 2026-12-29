#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AppealHousingChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_AdjacentYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_ValidFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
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
