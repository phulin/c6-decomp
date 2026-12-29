#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentToWonder.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentTerrainTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAnyAdjacentResource.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotImprovementTagMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotNearCapital.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotWonderEra.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "au/GameEffects/Requirements/PlotAdjacentToWonder.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238c360
void PlotAdjacentToWonder::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238c540
// Linux XP2 RVA 0x238c5f0
PlotAdjacentToWonder::~PlotAdjacentToWonder() {
    m_OnBuildingConstructedHandle.Unsubscribe();
    m_OnBuildingDestroyedHandle.Unsubscribe();
    m_OnBuildingPillagedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238c350
const char* PlotAdjacentToWonder::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_TO_WONDER";
}

// Linux XP2 RVA 0x238c610
RequirementState PlotAdjacentToWonder::TestAdjacentPlot(
    const GameCore::Map::Plot::Instance* center,
    const GameCore::Map::Plot::Instance* plot) {
    if (!plot) return RequirementState::NeverMet;
    if (center->GetOwner() != plot->GetOwner()) return RequirementState::NotMet;
    const auto& kCityAttributes = GameCore::City::CManager::GetAttributes(plot);
    if (!kCityAttributes.IsDistrictPillaged() && kCityAttributes.IsWonderComplete()) {
        return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x238c680
void PlotAdjacentToWonder::OnBuildingConstructed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes eBuilding) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    if (!buildings.At(static_cast<uint32_t>(eBuilding))->IsIsWonder()) return;
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x238c700
void PlotAdjacentToWonder::OnBuildingDestroyed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes eBuilding) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    if (!buildings.At(static_cast<uint32_t>(eBuilding))->IsIsWonder()) return;
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x238c780
void PlotAdjacentToWonder::OnBuildingPillageChanged(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes eBuilding) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    if (!buildings.At(static_cast<uint32_t>(eBuilding))->IsIsWonder()) return;
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x238c370
bool PlotAdjacentToWonder::AdjacentPlotRequirement_OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnBuildingConstructedHandle = signals.OnBuildingConstructed.Subscribe(
        // Linux XP2 RVA 0x2405f40
        [this](const GameCore::City::Instance* city, const GameCore::BuildingTypes& eBuilding, int, bool) {
            OnBuildingConstructed(city, eBuilding);
        });
    m_OnBuildingDestroyedHandle = signals.OnBuildingDestroyed.Subscribe(
        // Linux XP2 RVA 0x2406020
        [this](const GameCore::City::Instance* city, const GameCore::BuildingTypes& eBuilding, int, bool) {
            OnBuildingDestroyed(city, eBuilding);
        });
    m_OnBuildingPillagedHandle = signals.OnBuildingPillageChanged.Subscribe(
        // Linux XP2 RVA 0x2406100
        [this](const GameCore::City::Instance* city, const GameCore::BuildingTypes& eBuilding, bool) {
            OnBuildingPillageChanged(city, eBuilding);
        });
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToWonder>> autoregPlotAdjacentToWonder;
}
