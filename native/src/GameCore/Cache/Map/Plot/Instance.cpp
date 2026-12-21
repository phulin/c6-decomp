#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/City/Placement.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "Data/VariantContainer.hpp"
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
#include "GameCore/Cache/Map/EventStream/PlotAppealEntryValue.hpp"
#include "GameCore/Cache/Map/EventStream/PlotEntry.hpp"
#include "GameCore/Cache/Map/EventStream/PlotPropertiesEntry.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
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
#include "GameCore/Definitions/Functions.hpp"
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
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"
#include "GameCore/Map/Plot/Reflection/Constants1.hpp"
#include "GameCore/Map/Plot/Reflection/TerrainVis1.hpp"
#include "GameCore/Map/Plot/Reflection/Variants1.hpp"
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
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "Hex/GridPolicy_Base.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::Cache::Map::Plot {

static ::Data::TypedVariantVectorMap ms_kEmptyProperties;

// Linux XP2 RVA 0x27f7df0
Instance::Instance() : m_pkCachedProperties(nullptr) {}

} // namespace GameCore::Cache::Map::Plot

namespace GameCore::Cache::Map::Plot {

// Linux XP2 RVA 0x27f7e70
bool Instance::IsKindOf(uint uiType) const {
    return uiType == 0x49ec56a8 || GameCore::Map::Plot::Instance::IsKindOf(uiType);
}

// Linux XP2 RVA 0x27f7e80
bool Instance::IsFinalKindOf(uint uiType) const {
    return uiType == 0x49ec56a8;
}

// Linux XP2 RVA 0x27f8c90
int Instance::GetMovementCost() const {
    return m_kCacheVariants.m_iMovementCost;
}

// Linux XP2 RVA 0x27f8ca0
int Instance::GetDefenseModifier() const {
    return m_kCacheVariants.m_iDefenseModifier;
}

// Linux XP2 RVA 0x27f8cb0
int Instance::GetAppeal() const {
    return m_kVariants.m_iPlotAppeal;
}

// Linux XP2 RVA 0x27f8b30
const GameCore::Cache::Map::Plot::CityAttributes & Instance::GetCityAttributes() const {
    return GameCore::Cache::Map::CityPlots::GetAttributes(m_iCityAttributeIndex);
}

// Linux XP2 RVA 0x27f8b40
GameCore::Cache::Map::Plot::CityAttributes & Instance::EditCityAttributes() {
    using GameCore::Cache::Map::CityPlots;
    if (!m_iCityAttributeIndex) m_iCityAttributeIndex = static_cast<uint16>(CityPlots::AllocateAttributes());
    return CityPlots::EditAttributes(m_iCityAttributeIndex);
}

// Linux XP2 RVA 0x27f8bf0
const GameCore::Map::Plot::Instance::PropertyMap & Instance::GetCachedProperties() const {
    return m_pkCachedProperties ? *m_pkCachedProperties : ms_kEmptyProperties;
}

// Linux XP2 RVA 0x27f8c10
const GameCore::Map::Plot::Instance::PropertyMap & Instance::GetCachedProperties(uint hKey) const {
    if (m_pkCachedProperties) {
        auto* variant = m_pkCachedProperties->FindVariant(hKey);
        if (variant) {
            auto* properties = static_cast<::Data::TypedVariantKeyedContainer*>(*variant);
            if (properties) return *properties;
        }
    }
    return ms_kEmptyProperties;
}

// Linux XP2 RVA 0x2cc9c40
bool Instance::IsChokepoint() const {
    return m_kCacheVariants.m_bChokepoint;
}

// Linux XP2 RVA 0x27f8c60
int Instance::GetWorkerCount() const {
    return m_kCacheVariants.m_cWorkerCount;
}

// Linux XP2 RVA 0x27993a0
bool Instance::IsValidFoundLocation() const {
    return m_kCacheVariants.m_bValidFoundLocation;
}

// Linux XP2 RVA 0x27f8c70
bool Instance::IsForcedWorkedState() const {
    return m_kCacheVariants.m_bWorkedOverride;
}

// Linux XP2 RVA 0x27f8b60
void Instance::ClearCityAttributes() {
    CityPlots::DeallocateAttributes(m_iCityAttributeIndex);
    m_iCityAttributeIndex = 0;
}

// Linux XP2 RVA 0x27f8b80
void Instance::InitializeCityAttributes() {
    m_iCityAttributeIndex = 0;
}

} // namespace GameCore::Cache::Map::Plot

namespace GameCore::Cache::Map::Plot {

// Linux XP2 RVA 0x27f7e20
// Linux XP2 RVA 0x27f7e50
Instance::~Instance() {
    delete m_pkCachedProperties;
}

} // namespace GameCore::Cache::Map::Plot

namespace GameCore::Cache::Map::Plot {

// Linux XP2 RVA 0x27f7e90
void Instance::Initialize(const GameCore::Map::Plot::Instance* plot, bool) {
    m_pkArea = plot->m_pkArea;
    m_pkLandmass = plot->m_pkLandmass;
    m_pkRegion = plot->m_pkRegion;
    Fill(plot, &m_kConstants);
    Fill(plot, &m_kVariants, false);
    Fill(plot, &m_kCacheVariants);
    InitializeCityAttributes();
    const auto& city = plot->GetCityAttributes();
    if (city.IsValid()) EditCityAttributes().Update(city.m_kValues);
    delete m_pkCachedProperties;
    m_pkCachedProperties = nullptr;
}

// Linux XP2 RVA 0x27f7f40
void Instance::Fill(const GameCore::Map::Plot::Instance* plot, GameCore::Map::Plot::Reflection::Constants1* data) {
    const auto& source = plot->m_kConstants;
    data->m_iX = source.m_iX;
    data->m_iY = source.m_iY;
    data->m_eTerrainType = source.m_eTerrainType;
    data->m_eContinentType = source.m_eContinentType;
    data->m_eRiverEFlowDirection = source.m_eRiverEFlowDirection;
    data->m_eRiverSEFlowDirection = source.m_eRiverSEFlowDirection;
    data->m_eRiverSWFlowDirection = source.m_eRiverSWFlowDirection;
    data->m_iRiverCrossingCount = source.m_iRiverCrossingCount;
    data->m_cRiverCrossing = source.m_cRiverCrossing;
    data->m_bNEOfRiver = source.m_bNEOfRiver;
    data->m_bWOfRiver = source.m_bWOfRiver;
    data->m_bNWOfRiver = source.m_bNWOfRiver;
    data->m_bNEOfCliff = source.m_bNEOfCliff;
    data->m_bWOfCliff = source.m_bWOfCliff;
    data->m_bNWOfCliff = source.m_bNWOfCliff;
    data->m_bHills = source.m_bHills;
    data->m_bRoughFeature = source.m_bRoughFeature;
    data->m_bIsAdjacentToLand = source.m_bIsAdjacentToLand;
    data->m_bIsImpassable = source.m_bIsImpassable;
}

// Linux XP2 RVA 0x27f8040
void Instance::Fill(const GameCore::Map::Plot::Instance* plot, GameCore::Map::Plot::Reflection::Variants1* data, bool) {
    const auto& source = plot->m_kVariants;
    data->m_cUnitCount = source.m_cUnitCount;
    data->m_eFeatureType = source.m_eFeatureType;
    data->m_uiFeatureLayoutIndex = source.m_uiFeatureLayoutIndex;
    data->m_eResourceType = source.m_eResourceType;
    data->m_iResourceNum = source.m_iResourceNum;
    data->m_eImprovementType = source.m_eImprovementType;
    data->m_eImprovementOwner = source.m_eImprovementOwner;
    data->m_eRouteType = source.m_eRouteType;
    data->m_eRouteEra = source.m_eRouteEra;
    data->m_iPlotAppeal = source.m_iPlotAppeal;
    data->m_bImprovementPillaged = source.m_bImprovementPillaged;
    data->m_bRoutePillaged = source.m_bRoutePillaged;
    data->m_bRouteIsBridgey = source.m_bRouteIsBridgey;
    data->m_bStartingPlot = source.m_bStartingPlot;
    data->m_bFeatureAdded = source.m_bFeatureAdded;
    data->m_bIsFeatureVolatile = source.m_bIsFeatureVolatile;
    data->m_iPlotAppeal = plot->GetAppeal();
}

// Linux XP2 RVA 0x27f80f0
void Instance::Fill(const GameCore::Map::Plot::Instance* plot, GameCore::Map::Plot::Reflection::CacheVariants1* data) {
    data->m_iMovementCost = plot->GetMovementCost();
    data->m_bChokepoint = plot->GetRegion() && plot->GetRegion()->IsChokepoint(plot->GetLocation());
    data->m_cWorkerCount = plot->GetWorkerCount();
    data->m_iDefenseModifier = plot->GetDefenseModifier();
    const int x = plot->GetX();
    const int y = plot->GetY();
    data->m_bValidFoundLocation = GameCore::City::Placement::IsValidFoundLocation(PlayerTypes::NO_PLAYER, x, y) == 1;
    data->m_bWorkedOverride = plot->IsForcedWorkedState();
}

// Linux XP2 RVA 0x27f81c0
void Instance::Update(const GameCore::Map::Plot::Instance* plot, bool) {
    m_pkArea = plot->m_pkArea;
    m_pkLandmass = plot->m_pkLandmass;
    m_pkRegion = plot->m_pkRegion;
    Fill(plot, &m_kConstants);
    Fill(plot, &m_kVariants, false);
    Fill(plot, &m_kCacheVariants);
    const auto& city = plot->GetCityAttributes();
    if (city.IsValid()) EditCityAttributes().Update(city.m_kValues);
    else ClearCityAttributes();
}

// Linux XP2 RVA 0x27f8250
void Instance::Update(const EventStream::PlotEntry& event, bool) {
    GameCore::Cache::Context::EditMap().Update(event, *this);
    m_kConstants = event.m_kConstants;
    m_kVariants = event.m_kVariants;
    m_kCacheVariants = event.m_kCacheVariants;
    if (event.m_kCityAttributes.IsValid()) EditCityAttributes().Update(event.m_kCityAttributes);
    else ClearCityAttributes();
}

// Linux XP2 RVA 0x27f8440
void Instance::ClearCachedProperties(uint key) {
    if (m_pkCachedProperties) m_pkCachedProperties->RemoveVariant(key);
}

// Linux XP2 RVA 0x27f8670
void Instance::Fill(const GameCore::Map::Plot::Instance* plot,
                    GameCore::Map::Plot::Reflection::CityAttributes1* data, bool) {
    *data = plot->GetCityAttributes().m_kValues;
}

} // namespace GameCore::Cache::Map::Plot
