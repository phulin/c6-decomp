#include "GameEffects/Requirements/AttackerPlotImprovementTypeMatches.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "au/GameEffects/Requirements/AttackerPlotImprovementTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2374650
void AttackerPlotImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23747f0
// Linux XP2 RVA 0x2374870
AttackerPlotImprovementTypeMatches::~AttackerPlotImprovementTypeMatches() {
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2374640
const char* AttackerPlotImprovementTypeMatches::GetTypeName() {
    return "REQUIREMENT_ATTACKER_PLOT_IMPROVEMENT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x2374660
bool AttackerPlotImprovementTypeMatches::AttackerPlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_eImprovementType = GameCore::ImprovementTypes(args.GetDefinitionIndex(
        "ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));

    auto& signals = parameters.GameEffects.GetSignals();
    m_ImprovementConstructedEventHandle = signals.OnImprovementConstructed.Subscribe(
        [this](const GameCore::Map::Plot::Instance* plot,
               const GameCore::ImprovementInitializationParameters& improvement) {
            // Linux XP2 RVA 0x23fd680
            OnImprovementConstructedOrDestroyed(plot, improvement.m_eType);
        });
    m_ImprovementDestroyedEventHandle = signals.OnImprovementDestroyed.Subscribe(
        [this](const GameCore::Map::Plot::Instance* plot, GameCore::PlayerTypes,
               GameCore::ImprovementTypes improvement, bool) {
            // Linux XP2 RVA 0x23fd760
            OnImprovementConstructedOrDestroyed(plot, improvement);
        });
    return true;
}

// Linux XP2 RVA 0x23748c0
void AttackerPlotImprovementTypeMatches::OnImprovementConstructedOrDestroyed(
    const GameCore::Map::Plot::Instance * plot,
    GameCore::ImprovementTypes) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<IPlotInterface>();
    const auto* subject = view ? view->GetPlot() : nullptr;
    if (subject && subject->GetIndex() == plot->GetIndex()) SetState(true);
}

// Linux XP2 RVA 0x2374890
RequirementState AttackerPlotImprovementTypeMatches::TestPlot(const GameCore::Map::Plot::Instance* plot) {
    if (plot && plot->GetImprovementType() == m_eImprovementType)
        return RequirementState::Met;
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/AttackerPlotImprovementTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AttackerPlotImprovementTypeMatches>> autoregAttackerPlotImprovementTypeMatches;
}
