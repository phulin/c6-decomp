#include "Data/TypedVariantKeyedContainer.hpp"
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

// Linux XP2 RVA 0x27f7df0
Instance::Instance() = default;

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
