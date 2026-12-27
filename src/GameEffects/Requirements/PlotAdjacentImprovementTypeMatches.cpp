#include "GameEffects/Requirements/PlotAdjacentImprovementTypeMatches.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/ImprovementReference.hpp"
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
#include "au/GameEffects/Requirements/PlotAdjacentImprovementTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238b5a0
void PlotAdjacentImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238b830
// Linux XP2 RVA 0x238b900
PlotAdjacentImprovementTypeMatches::~PlotAdjacentImprovementTypeMatches() {
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
    m_ImprovementPillagedEventHandle.Unsubscribe();
    m_ImprovementRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238b590
const char* PlotAdjacentImprovementTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_IMPROVEMENT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x238b5b0
bool PlotAdjacentImprovementTypeMatches::AdjacentPlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_eImprovementType = static_cast<GameCore::ImprovementTypes>(arguments.GetDefinitionIndex(
        "ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), -1));

    auto& signals = parameters.GameEffects.GetSignals();
    m_ImprovementConstructedEventHandle = signals.OnImprovementConstructed.Subscribe(
        // Linux XP2 RVA 0x2405a20
        [this](GameCore::Map::Plot::Instance* plot,
               const GameCore::ImprovementInitializationParameters& improvement) {
            OnImprovementConstructedOrDestroyed(GameEffects::ImprovementReference::Create(
                plot, GameCore::ImprovementInitializationParameters(improvement.m_eType)));
        });
    m_ImprovementDestroyedEventHandle = signals.OnImprovementDestroyed.Subscribe(
        // Linux XP2 RVA 0x2405b40
        [this](GameCore::Map::Plot::Instance* plot, GameCore::PlayerTypes,
               GameCore::ImprovementTypes improvement, bool) {
            OnImprovementConstructedOrDestroyed(GameEffects::ImprovementReference::Create(
                plot, GameCore::ImprovementInitializationParameters(improvement)));
        });
    auto onImprovementChanged =
        // Linux XP2 RVA 0x2405c60
        [this](GameCore::Map::Plot::Instance* plot, GameCore::ImprovementTypes improvement) {
            OnImprovementConstructedOrDestroyed(GameEffects::ImprovementReference::Create(
                plot, GameCore::ImprovementInitializationParameters(improvement)));
        };
    m_ImprovementPillagedEventHandle = signals.OnImprovementPillaged.Subscribe(onImprovementChanged);
    m_ImprovementRepairedEventHandle = signals.OnImprovementRepaired.Subscribe(onImprovementChanged);
    return true;
}

// Linux XP2 RVA 0x238b960
void PlotAdjacentImprovementTypeMatches::OnImprovementConstructedOrDestroyed(
    const GameEffects::ImprovementReference& improvement) {
    if (improvement.eImprovement == m_eImprovementType) SetState(true);
}

// Linux XP2 RVA 0x238b920
RequirementState PlotAdjacentImprovementTypeMatches::TestAdjacentPlot(
    const GameCore::Map::Plot::Instance*, const GameCore::Map::Plot::Instance* plot) {
    if (plot->GetImprovementType() == m_eImprovementType && !plot->IsImprovementPillaged())
        return RequirementState::Met;
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotAdjacentImprovementTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches>> autoregPlotAdjacentImprovementTypeMatches;
}
