#include "GameEffects/Requirements/PlotAdjacentToWonder.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
#include "GameEffects/Requirements/PlotImprovementTagMatches.hpp"
#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameEffects/Requirements/PlotWonderEra.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotAdjacentToWonder.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentToWonder>> autoregPlotAdjacentToWonder;
}
