#include "GameEffects/Requirements/PlotAdjacentBuildingTypeMatches.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
#include "GameEffects/Requirements/PlotImprovementTagMatches.hpp"
#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameEffects/Requirements/PlotWonderEra.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/Message/Signal.inl"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotAdjacentBuildingTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches>> autoregPlotAdjacentBuildingTypeMatches;
}
