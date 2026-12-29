#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentBuildingTypeMatches.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentTerrainTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAnyAdjacentResource.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotImprovementTagMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotNearCapital.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotWonderEra.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameEffects/Requirements/PlotAdjacentBuildingTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2389e70
void PlotAdjacentBuildingTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Description("Is there an adjacent plot that contains the specified building?");
    info.Argument("BuildingType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_BUILDING")
        .IsRequired();
}

// Linux XP2 RVA 0x238a0d0
// Linux XP2 RVA 0x238a180
PlotAdjacentBuildingTypeMatches::~PlotAdjacentBuildingTypeMatches() {
    m_BuildingConstructedEventHandle.Unsubscribe();
    m_BuildingDestroyedEventHandle.Unsubscribe();
    m_BuildingPillagedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2389e60
const char* PlotAdjacentBuildingTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_BUILDING_TYPE_MATCHES";
}

// Linux XP2 RVA 0x2389ec0
bool PlotAdjacentBuildingTypeMatches::AdjacentPlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    m_eBuildingType = static_cast<GameCore::BuildingTypes>(-1);

    GameEffects::ArgumentProcessor arguments(parameters);
    const auto& buildingDefinitions = GameCore::Definitions::GetBuildingDefinitions();
    m_eBuildingType = static_cast<GameCore::BuildingTypes>(arguments.GetDefinitionIndex(
        "BuildingType", buildingDefinitions, -1));
    if (m_eBuildingType == static_cast<GameCore::BuildingTypes>(-1)) return false;

    const auto onBuildingChanged =
        // Linux XP2 RVA 0x24055c0
        [this](GameCore::City::Instance*, GameCore::BuildingTypes building, int, bool) {
            OnBuildingChanged(building);
        };
    auto& signals = parameters.GameEffects.GetSignals();
    m_BuildingConstructedEventHandle = signals.OnBuildingConstructed.Subscribe(onBuildingChanged);
    m_BuildingDestroyedEventHandle = signals.OnBuildingDestroyed.Subscribe(onBuildingChanged);

    // Linux XP2 RVA 0x24056a0
    const auto onBuildingPillageChanged =
        [this](const GameCore::City::Instance*, GameCore::BuildingTypes building, bool) {
            OnBuildingChanged(building);
        };
    m_BuildingPillagedEventHandle = signals.OnBuildingPillageChanged.Subscribe(onBuildingPillageChanged);
    return true;
}

// Linux XP2 RVA 0x238a1a0
GameEffects::RequirementState PlotAdjacentBuildingTypeMatches::TestAdjacentPlot(
    const GameCore::Map::Plot::Instance*, const GameCore::Map::Plot::Instance* adjacentPlot) {
    const auto attributes = adjacentPlot->GetCityAttributes();
    const auto cityID = attributes.GetOwningCity();
    const auto* city = GameCore::City::CManager::GetCity(cityID);
    if (city) {
        const auto& buildings = city->GetBuildings();
        const auto isPillaged = buildings.IsPillaged(m_eBuildingType);
        const auto buildingLocation = buildings.GetBuildingLocation(m_eBuildingType);
        if (!isPillaged && buildingLocation == adjacentPlot->GetIndex())
            return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238a250
void PlotAdjacentBuildingTypeMatches::OnBuildingChanged(GameCore::BuildingTypes building) {
    if (m_eBuildingType == building) SetState(true);
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches>> autoregPlotAdjacentBuildingTypeMatches;
}
