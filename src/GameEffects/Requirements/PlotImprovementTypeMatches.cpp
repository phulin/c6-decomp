#include "GameEffects/Requirements/PlotImprovementTypeMatches.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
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
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameEffects/IPlotYieldsInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameEffects/Instance.hpp"
#include "au/GameEffects/Requirements/PlotImprovementTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238ddd0
void PlotImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238e1c0
// Linux XP2 RVA 0x238e2b0
PlotImprovementTypeMatches::~PlotImprovementTypeMatches() {
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
    m_ImprovementPillagedEventHandle.Unsubscribe();
    m_ImprovementRepairedEventHandle.Unsubscribe();
    m_UnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238ddc0
const char* PlotImprovementTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_IMPROVEMENT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x238dde0
bool PlotImprovementTypeMatches::OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    const auto& subject = GetSubject();
    const auto* plot = subject->QueryInterface<IPlotInterface>();
    if (!plot) return false;

    const auto* unit = subject->TryQueryInterface<IUnitInterface>();
    const auto* player = subject->TryQueryInterface<IPlayerInterface>();

    GameEffects::ArgumentProcessor arguments(parameters);
    m_eImprovementType = static_cast<GameCore::ImprovementTypes>(arguments.GetDefinitionIndex(
        "ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), -1));
    m_bFixedPlot = plot->IsFixedLocation();
    m_ePlayer = player ? player->GetPlayerId() : static_cast<GameCore::PlayerTypes>(-1);

    auto& signals = parameters.GameEffects.GetSignals();
    m_ImprovementConstructedEventHandle = signals.OnImprovementConstructed.Subscribe(
        // Linux XP2 RVA 0x2406bd0
        [this](const GameCore::Map::Plot::Instance* changedPlot,
               const GameCore::ImprovementInitializationParameters& improvement) {
            OnImprovementConstructedOrDestroyed(changedPlot, improvement.m_eType);
        });
    m_ImprovementDestroyedEventHandle = signals.OnImprovementDestroyed.Subscribe(
        // Linux XP2 RVA 0x2406cb0
        [this](const GameCore::Map::Plot::Instance* changedPlot, GameCore::PlayerTypes,
               GameCore::ImprovementTypes improvement, bool) {
            OnImprovementConstructedOrDestroyed(changedPlot, improvement);
        });
    const auto changed =
        // Linux XP2 RVA 0x2406d90
        [this](GameCore::Map::Plot::Instance* changedPlot,
               GameCore::ImprovementTypes improvement) {
            OnImprovementConstructedOrDestroyed(changedPlot, improvement);
        };
    m_ImprovementPillagedEventHandle = signals.OnImprovementPillaged.Subscribe(changed);
    m_ImprovementRepairedEventHandle = signals.OnImprovementRepaired.Subscribe(changed);

    if (unit) {
        m_UnitMovedEventHandle = parameters.GameEffects.GetGameEventHandler().WhenUnitMoves(
            unit->GetUnitComponentId(),
            // Linux XP2 RVA 0x2406e70
            [this](GameCore::Unit::Instance*, const GameCore::PlotCoord&,
                   const GameCore::PlotCoord&) {
                Invalidate();
            });
    }
    return true;
}

// Linux XP2 RVA 0x238e3b0
void PlotImprovementTypeMatches::OnImprovementConstructedOrDestroyed(
    const GameCore::Map::Plot::Instance * plot,
    GameCore::ImprovementTypes) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) SetState(true);
}

// Linux XP2 RVA 0x238e2d0
RequirementState PlotImprovementTypeMatches::Test() {
    const auto& subject = GetSubject();
    const auto* view = subject->QueryInterface<IPlotInterface>();
    if (!view) return RequirementState::NeverMet;
    const auto* plot = view->GetPlot();
    if (!plot) return RequirementState::NotMet;
    if (const auto* yields = subject->TryQueryInterface<IPlotYieldsInterface>()) {
        const auto type = yields->GetPlotYields().GetImprovementOverride();
        if (type != GameCore::ImprovementTypes::NO_IMPROVEMENT && type == m_eImprovementType)
            return RequirementState::Met;
    }
    if (plot->GetImprovementType() == m_eImprovementType && !plot->IsImprovementPillaged())
        return RequirementState::Met;
    return GameCore::Context::Globals::GetMap()->GetImprovementBuilder().CanEverHave(m_eImprovementType, m_ePlayer)
        ? RequirementState::NotMet : RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotImprovementTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotImprovementTypeMatches>> autoregPlotImprovementTypeMatches;
}
