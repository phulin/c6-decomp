#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/Resource.hpp"
#include "Database/IDatabaseQuery1.hpp"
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

// Linux XP2 RVA 0x231dd80
void Resource::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x226b500
Resource::Resource() = default;

// Linux XP2 RVA 0x227fb50
// Linux XP2 RVA 0x227fc10
Resource::~Resource() = default;

// Linux XP2 RVA 0x2283780
int32 Resource::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x226b640
void Resource::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x1fcd1c0
uint32 Resource::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x22fccb0
void Resource::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x1fe7d70
uint32 Resource::GetTypeHash() const {
    return m_ResourceTypeHash;
}

// Linux XP2 RVA 0x20e33f0
const char * Resource::GetTypeName() const {
    return m_ResourceType.c_str();
}

// Linux XP2 RVA 0x2d0cc20
bool Resource::IsAdjacentToLand() const {
    return m_AdjacentToLand;
}

// Linux XP2 RVA 0x226b650
void Resource::SetIsAdjacentToLand(bool adjacentToLand) {
    m_AdjacentToLand = adjacentToLand;
}

// Linux XP2 RVA 0x226b660
void Resource::SetIsClumped(bool clumped) {
    m_Clumped = clumped;
}

// Linux XP2 RVA 0x2d85380
int32 Resource::GetFrequency() const {
    return m_Frequency;
}

// Linux XP2 RVA 0x226b670
void Resource::SetFrequency(int32 frequency) {
    m_Frequency = frequency;
}

// Linux XP2 RVA 0x2be57c0
int32 Resource::GetHappiness() const {
    return m_Happiness;
}

// Linux XP2 RVA 0x226b680
void Resource::SetHappiness(int32 happiness) {
    m_Happiness = happiness;
}

// Linux XP2 RVA 0x2d0cc00
bool Resource::IsLakeEligible() const {
    return m_LakeEligible;
}

// Linux XP2 RVA 0x226b690
void Resource::SetIsLakeEligible(bool lakeEligible) {
    m_LakeEligible = lakeEligible;
}

// Linux XP2 RVA 0x264cae0
const char * Resource::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2215160
void Resource::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2d0cbf0
bool Resource::IsNoRiver() const {
    return m_NoRiver;
}

// Linux XP2 RVA 0x226b6a0
void Resource::SetIsNoRiver(bool noRiver) {
    m_NoRiver = noRiver;
}

// Linux XP2 RVA 0x2be57d0
const char * Resource::GetPeakEra() const {
    return m_PeakEra.c_str();
}

// Linux XP2 RVA 0x2215180
void Resource::SetPeakEra(const char * peakEra) {
    if (peakEra) m_PeakEra = peakEra;
    else m_PeakEra.Empty();
}

// Linux XP2 RVA 0x2b74d70
const char * Resource::GetPrereqCivic() const {
    return m_PrereqCivic.IsValid() ? m_PrereqCivic.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x22151a0
void Resource::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = ::String::Basic(prereqCivic);
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x242bf60
const char * Resource::GetPrereqTech() const {
    return m_PrereqTech.IsValid() ? m_PrereqTech.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2215200
void Resource::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = ::String::Basic(prereqTech);
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x2d0cc10
bool Resource::IsRequiresRiver() const {
    return m_RequiresRiver;
}

// Linux XP2 RVA 0x226b6b0
void Resource::SetIsRequiresRiver(bool requiresRiver) {
    m_RequiresRiver = requiresRiver;
}

// Linux XP2 RVA 0x20f3600
const char * Resource::GetResourceClassType() const {
    return m_ResourceClassType.c_str();
}

// Linux XP2 RVA 0x20a0de0
uint32 Resource::GetResourceClassTypeHash() const {
    return m_ResourceClassTypeHash;
}

// Linux XP2 RVA 0x2215260
void Resource::SetResourceClassType(const char * resourceClassType) {
    if (resourceClassType) m_ResourceClassType = resourceClassType;
    else m_ResourceClassType.Empty();
    m_ResourceClassTypeHash = resourceClassType ? GameCore::Utilities::MakeHash(resourceClassType) : 0;
}

// Linux XP2 RVA 0x1fe6ad0
const char * Resource::GetResourceType() const {
    return m_ResourceType.c_str();
}

// Linux XP2 RVA 0x20dfa00
uint32 Resource::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}

// Linux XP2 RVA 0x22152a0
void Resource::SetResourceType(const char * resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.Empty();
    m_ResourceTypeHash = resourceType ? GameCore::Utilities::MakeHash(resourceType) : 0;
}

// Linux XP2 RVA 0x226b6c0
void Resource::SetRevealedEra(int32 revealedEra) {
    m_RevealedEra = revealedEra;
}

// Linux XP2 RVA 0x2d85390
int32 Resource::GetSeaFrequency() const {
    return m_SeaFrequency;
}

// Linux XP2 RVA 0x226b6d0
void Resource::SetSeaFrequency(int32 seaFrequency) {
    m_SeaFrequency = seaFrequency;
}

// Linux XP2 RVA 0x21d5560
const Resource_HarvestReferenceCollection & Resource::GetHarvests() const {
    return m_Harvests;
}

// Linux XP2 RVA 0x231fb50
void Resource::SetHarvests(Resource_HarvestReferenceCollection && harvests) {
    m_Harvests = std::move(harvests);
}

// Linux XP2 RVA 0x231fc10
void Resource::SetImprovementAdjacentResourceCollection(Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection) {
    m_ImprovementAdjacentResourceCollection = std::move(improvementAdjacentResourceCollection);
}

// Linux XP2 RVA 0x2194c70
const Improvement_ValidResourceReferenceCollection & Resource::GetImprovementCollection() const {
    return m_ImprovementCollection;
}

// Linux XP2 RVA 0x231fc40
void Resource::SetImprovementCollection(Improvement_ValidResourceReferenceCollection && improvementCollection) {
    m_ImprovementCollection = std::move(improvementCollection);
}

// Linux XP2 RVA 0x2b74860
const Civic * Resource::GetPrereqCivicReference() const {
    return m_PrereqCivicReference;
}

// Linux XP2 RVA 0x231fc70
void Resource::SetPrereqCivicReference(const Civic * prereqCivicReference) {
    m_PrereqCivicReference = prereqCivicReference;
}

// Linux XP2 RVA 0x242bf90
const Technology * Resource::GetPrereqTechReference() const {
    return m_PrereqTechReference;
}

// Linux XP2 RVA 0x231fca0
void Resource::SetPrereqTechReference(const Technology * prereqTechReference) {
    m_PrereqTechReference = prereqTechReference;
}

// Linux XP2 RVA 0x21d68a0
const ProjectReferenceCollection & Resource::GetResourceProjectCollection() const {
    return m_ResourceProjectCollection;
}

// Linux XP2 RVA 0x231fcd0
void Resource::SetResourceProjectCollection(ProjectReferenceCollection && resourceProjectCollection) {
    m_ResourceProjectCollection = std::move(resourceProjectCollection);
}

// Linux XP2 RVA 0x231fd00
void Resource::SetStartBiasResourceCollection(StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    m_StartBiasResourceCollection = std::move(startBiasResourceCollection);
}

// Linux XP2 RVA 0x20dff10
const UnitReferenceCollection & Resource::GetStrategicUnitCollection() const {
    return m_StrategicUnitCollection;
}

// Linux XP2 RVA 0x231fd30
void Resource::SetStrategicUnitCollection(UnitReferenceCollection && strategicUnitCollection) {
    m_StrategicUnitCollection = std::move(strategicUnitCollection);
}

// Linux XP2 RVA 0x2320020
void Resource::SetTradeRouteYieldChanges(Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    m_TradeRouteYieldChanges = std::move(tradeRouteYieldChanges);
}

// Linux XP2 RVA 0x2d0cc80
const TerrainReferenceCollection & Resource::GetValidTerrains() const {
    return m_ValidTerrains;
}

// Linux XP2 RVA 0x23200e0
void Resource::SetValidTerrains(TerrainReferenceCollection && validTerrains) {
    m_ValidTerrains = std::move(validTerrains);
}

// Linux XP2 RVA 0x21d6820
const Resource_YieldChangeReferenceCollection & Resource::GetYieldChangeCollection() const {
    return m_YieldChangeCollection;
}

// Linux XP2 RVA 0x23203d0
void Resource::SetYieldChangeCollection(Resource_YieldChangeReferenceCollection && yieldChangeCollection) {
    m_YieldChangeCollection = std::move(yieldChangeCollection);
}

} // namespace GameCore::Definition
