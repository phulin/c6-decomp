#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_AttackerPlotImprovementDefenseStrength.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength>> autoregAttackerPlotImprovementDefenseStrength;
}
