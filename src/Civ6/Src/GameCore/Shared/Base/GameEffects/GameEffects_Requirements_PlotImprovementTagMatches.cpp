#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotImprovementTagMatches.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/PlotImprovementTagMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238d9f0
void PlotImprovementTagMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238dc30
// Linux XP2 RVA 0x238dcc0
PlotImprovementTagMatches::~PlotImprovementTagMatches() {
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238d9e0
const char* PlotImprovementTagMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_IMPROVEMENT_TAG_MATCHES";
}

// Linux XP2 RVA 0x238da00
bool PlotImprovementTagMatches::PlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_Tag = arguments.GetStringValue("Tag", "");

    // Linux XP2 RVA 0x2406a10
    auto improvementConstructed = [this](
        const GameCore::Map::Plot::Instance * plot,
        const GameCore::ImprovementInitializationParameters & parameters) {
        OnImprovementConstructedOrDestroyed(plot, parameters.m_eType);
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_ImprovementConstructedEventHandle = signals.OnImprovementConstructed.Subscribe(improvementConstructed);

    // Linux XP2 RVA 0x2406af0
    auto improvementDestroyed = [this](
        const GameCore::Map::Plot::Instance * plot,
        GameCore::PlayerTypes,
        GameCore::ImprovementTypes improvement,
        bool) {
        OnImprovementConstructedOrDestroyed(plot, improvement);
    };
    m_ImprovementDestroyedEventHandle = signals.OnImprovementDestroyed.Subscribe(improvementDestroyed);
    return true;
}

// Linux XP2 RVA 0x238dce0
GameEffects::RequirementState PlotImprovementTagMatches::TestPlot(
    const GameCore::Map::Plot::Instance * plot) {
    const auto improvementType = plot->GetImprovementType();
    if (improvementType == GameCore::ImprovementTypes::NO_IMPROVEMENT)
        return GameEffects::RequirementState::NotMet;
    if (plot->IsImprovementPillaged()) return GameEffects::RequirementState::NotMet;

    const auto * improvement = GameCore::Definitions::GetImprovementDefinitions().At(
        static_cast<unsigned int>(improvementType));
    if (!improvement) return GameEffects::RequirementState::NotMet;

    const auto improvementHash = improvement->GetTypeHash();
    const auto * tags = GameCore::Context::Globals::GetTags();
    return tags->HasTag(improvementHash, m_Tag)
        ? GameEffects::RequirementState::Met
        : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238dd60
void PlotImprovementTagMatches::OnImprovementConstructedOrDestroyed(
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
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotImprovementTagMatches>> autoregPlotImprovementTagMatches;
}
