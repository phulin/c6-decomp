#include <algorithm>

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"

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

#include "CivTech/Libs/Math/Common/Math_HexGrid.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_AllPlotYields.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_PlotYields.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include <utility>

namespace GameEffects {

// Linux XP2 RVA 0x23f1840
PlotYields::Handle PlotYields::AddPlotYields(
    const GameCore::Map::Plot::Instance * pPlot,
    const GameCore::City::Instance * pCity,
    GameCore::ImprovementTypes eImprovementOverride) {
    GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> allocator;
    GameEffects::ModifierObjectReference object = std::allocate_shared<GameEffects::Objects::PlotYields>(
        allocator, pPlot, pCity, eImprovementOverride);
    const Handle handle = ++m_Counter;
    object->SetInstanceId(handle);
    m_ObjectHandles.push_back(handle);
    m_Objects.push_back(object);
    m_CollectionItemAddedEvent.Dispatch(object);
    return handle;
}

// Linux XP2 RVA 0x23f1970
void PlotYields::RemovePlotYields(Handle handle) {
    const auto range = std::equal_range(m_ObjectHandles.begin(), m_ObjectHandles.end(), handle);
    if (range.first == range.second) return;

    const auto index = range.first - m_ObjectHandles.begin();
    auto object = m_Objects.at(index);
    m_ObjectHandles.erase(m_ObjectHandles.begin() + index);
    m_Objects.erase(m_Objects.begin() + index);
    m_GameEffects.GetModifierSystem().ObjectDestroyed(object);
}

// Linux XP2 RVA 0x2328850
void PlotYields::RemoveAllPlotYields() {
    GameEffects::ModifierObjectReferenceList objects(std::move(m_Objects));
    m_ObjectHandles.clear();
    m_Objects.clear();
    for (auto & object : objects)
        m_GameEffects.GetModifierSystem().ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23f1b40
ModifierReferenceList PlotYields::GetModifiers(Handle handle) {
    const auto range = std::equal_range(m_ObjectHandles.begin(), m_ObjectHandles.end(), handle);
    if (range.first != range.second && *range.first == handle) {
        const auto index = range.first - m_ObjectHandles.begin();
        const auto & object = m_Objects[index];
        return m_GameEffects.GetModifierSystem().GetModifiersAffecting(object);
    }
    ModifierReferenceList empty;
    return empty;
}

// Linux XP2 RVA 0x23f1c20
const GameEffects::PlotYieldData * PlotYields::GetPlotYields(Handle handle) const {
    const auto range = std::equal_range(m_ObjectHandles.begin(), m_ObjectHandles.end(), handle);
    if (range.first == range.second) return nullptr;

    const auto index = static_cast<size_t>(range.first - m_ObjectHandles.begin());
    const auto & object = m_Objects[index];
    if (!object) return nullptr;
    const auto * plotYields = object->QueryInterface<GameEffects::IPlotYieldsInterface>();
    if (!plotYields) return nullptr;
    return &plotYields->GetPlotYields();
}

// Linux XP2 RVA 0x23f1ca0
const GameCore::City::Instance * PlotYieldData::GetCity() const { return m_pCity; }

// Linux XP2 RVA 0x23531c0
void PlotYieldData::ChangePlotYield(GameCore::YieldTypes type, int amount) {
    const auto found = std::find_if(m_PlotYields.begin(), m_PlotYields.end(), [&type](const YieldData& yield) {
        return std::get<0>(yield) == type;
    });
    if (found != m_PlotYields.end()) {
        std::get<1>(*found) += amount;
    } else {
        m_PlotYields.emplace_back(type, amount);
    }
}

// Linux XP2 RVA 0x23f1cb0
int PlotYieldData::GetPlotYield(GameCore::YieldTypes type) const {
    for (const auto& c6b32 : m_PlotYields) { auto& yield = std::get<0>(c6b32); (void)yield; auto& value = std::get<1>(c6b32); (void)value;
        if (yield == type) return value; }
    return 0;
}

// Linux XP2 RVA 0x23f1ce0
std::vector<std::tuple<GameCore::YieldTypes, int>> PlotYieldData::GetPlotYields() const {
    return m_PlotYields;
}

PlotYields::~PlotYields() = default;

PlotYields::PlotYields(GameEffects::Instance & gameEffects)
    : m_GameEffects(gameEffects),
      m_Counter(0),
      m_CollectionItemAddedEvent(),
      m_ObjectHandles(),
      m_Objects() {}

GameCore::ImprovementTypes PlotYieldData::GetImprovementOverride() const { return m_eImprovementOverride; }

const GameCore::Map::Plot::Instance * PlotYieldData::GetPlot() const { return m_pPlot; }

PlotYieldData::PlotYieldData(const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance * city, GameCore::ImprovementTypes improvement)
    : m_pCity(city), m_pPlot(plot), m_eImprovementOverride(improvement) {}

PlotIndex PlotYieldData::GetPlotIndex() const {
    return m_pPlot ? m_pPlot->GetIndex() : -1;
}

GameCore::PlotCoord PlotYieldData::GetPlotLocation() const {
    return m_pPlot ? m_pPlot->GetLocation() : GameCore::PlotCoord{};
}

} // namespace GameEffects

const GameEffects::ModifierObjectReferenceList & GameEffects::PlotYields::GetCollection() const { return m_Objects; }

GameEffects::SignalWithObject & GameEffects::PlotYields::GetCollectionItemAddedEvent() { return m_CollectionItemAddedEvent; }
