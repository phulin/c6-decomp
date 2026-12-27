#include "GameCore/Definition/ImprovementDefense.inl"
#include "GameEffects/Requirements/AttackerPlotImprovementDefenseStrength.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/ImprovementReference.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Game/Signals.hpp"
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
#include "au/GameEffects/Requirements/AttackerPlotImprovementDefenseStrength.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2374150
void AttackerPlotImprovementDefenseStrength::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2374420
// Linux XP2 RVA 0x2374550
AttackerPlotImprovementDefenseStrength::~AttackerPlotImprovementDefenseStrength() {
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
    m_ImprovementPillagedEventHandle.Unsubscribe();
    m_ImprovementRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2374140
const char* AttackerPlotImprovementDefenseStrength::GetTypeName() {
    return "REQUIREMENT_ATTACKER_PLOT_IMPROVEMENT_DEFENSE_STRENGTH";
}

// Linux XP2 RVA 0x2374160
bool AttackerPlotImprovementDefenseStrength::AttackerPlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", FixedPointT<8>(0)).AsInt();

    auto& signals = parameters.GameEffects.GetSignals();
    m_ImprovementConstructedEventHandle = signals.OnImprovementConstructed.Subscribe(
        // Linux XP2 RVA 0x23fd3e0
        [this](const GameCore::Map::Plot::Instance* plot,
               const GameCore::ImprovementInitializationParameters& improvement) {
            OnImprovementConstructedOrDestroyed(plot, improvement.m_eType);
        });
    m_ImprovementDestroyedEventHandle = signals.OnImprovementDestroyed.Subscribe(
        // Linux XP2 RVA 0x23fd4c0
        [this](const GameCore::Map::Plot::Instance* plot, GameCore::PlayerTypes,
               GameCore::ImprovementTypes improvement, bool) {
            OnImprovementConstructedOrDestroyed(plot, improvement);
        });
    const auto improvementChanged =
        // Linux XP2 RVA 0x23fd5a0
        [this](GameCore::Map::Plot::Instance* plot, GameCore::ImprovementTypes improvement) {
            OnImprovementConstructedOrDestroyed(plot, improvement);
        };
    m_ImprovementPillagedEventHandle = signals.OnImprovementPillaged.Subscribe(improvementChanged);
    m_ImprovementRepairedEventHandle = signals.OnImprovementRepaired.Subscribe(improvementChanged);
    return true;
}

// Linux XP2 RVA 0x2374570
GameEffects::RequirementState AttackerPlotImprovementDefenseStrength::TestPlot(
    const GameCore::Map::Plot::Instance* plot) {
    if (plot) {
        if (!plot->IsImprovementPillaged() &&
            plot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT) {
            const GameCore::Definition::ImprovementReference improvementDef =
                GameCore::Definitions::GetImprovementDefinitions().Find(
                    static_cast<unsigned>(plot->GetImprovementType()));
            if (m_iAmount <= improvementDef->GetDefenseModifier())
                return GameEffects::RequirementState::Met;
        }
        return GameEffects::RequirementState::NotMet;
    }
    return GameEffects::RequirementState::NeverMet;
}

// Linux XP2 RVA 0x23745e0
void AttackerPlotImprovementDefenseStrength::OnImprovementConstructedOrDestroyed(
    const GameCore::Map::Plot::Instance * plot,
    GameCore::ImprovementTypes) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    const auto* subject = view ? view->GetPlot() : nullptr;
    if (subject && subject->GetIndex() == plot->GetIndex()) SetState(true);
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/AttackerPlotImprovementDefenseStrength.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength>> autoregAttackerPlotImprovementDefenseStrength;
}
