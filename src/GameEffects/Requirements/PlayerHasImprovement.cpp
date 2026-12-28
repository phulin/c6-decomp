#include "GameEffects/Requirements/PlayerHasImprovement.hpp"
#include "GameEffects/ImprovementReference.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "au/GameEffects/Requirements/PlayerHasImprovement.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2383190
void PlayerHasImprovement::GetTypeInfo(GameEffects::TypeInfo &) {}



// Linux XP2 RVA 0x2383180
const char* PlayerHasImprovement::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_IMPROVEMENT";
}

// Linux XP2 RVA 0x23831a0
bool PlayerHasImprovement::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_eImprovementType = GameCore::ImprovementTypes(args.GetDefinitionIndex(
        "ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));

    auto& signals = parameters.GameEffects.GetSignals();
    m_ImprovementConstructedEventHandle = signals.OnImprovementConstructed.Subscribe(
        // Linux XP2 RVA 0x2402fd0
        [this](GameCore::Map::Plot::Instance* plot,
               const GameCore::ImprovementInitializationParameters& improvement) {
            OnImprovementConstructedOrDestroyed(GameEffects::ImprovementReference::Create(
                plot, GameCore::ImprovementInitializationParameters(improvement.m_eType)));
        });
    m_ImprovementDestroyedEventHandle = signals.OnImprovementDestroyed.Subscribe(
        // Linux XP2 RVA 0x24030f0
        [this](GameCore::Map::Plot::Instance* plot, GameCore::PlayerTypes,
               GameCore::ImprovementTypes improvement, bool) {
            OnImprovementConstructedOrDestroyed(GameEffects::ImprovementReference::Create(
                plot, GameCore::ImprovementInitializationParameters(improvement)));
        });
    auto onImprovementChanged =
        // Linux XP2 RVA 0x2403210
        [this](GameCore::Map::Plot::Instance* plot, GameCore::ImprovementTypes improvement) {
            OnImprovementConstructedOrDestroyed(GameEffects::ImprovementReference::Create(
                plot, GameCore::ImprovementInitializationParameters(improvement)));
        };
    m_ImprovementPillagedEventHandle = signals.OnImprovementPillaged.Subscribe(onImprovementChanged);
    m_ImprovementRepairedEventHandle = signals.OnImprovementRepaired.Subscribe(onImprovementChanged);
    return true;
}

// Linux XP2 RVA 0x2383510
RequirementState PlayerHasImprovement::Test() {
    const auto* player = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (player && player->GetStats().GetNumImprovementsOfType(m_eImprovementType) > 0)
        return RequirementState::Met;
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2383560
void PlayerHasImprovement::OnImprovementConstructedOrDestroyed(const ImprovementReference & improvement) {
    if (improvement.eImprovement == m_eImprovementType) SetState(true);
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasImprovement>> autoregPlayerHasImprovement;
}

namespace GameEffects::Requirements {

PlayerHasImprovement::~PlayerHasImprovement() {
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
    m_ImprovementPillagedEventHandle.Unsubscribe();
    m_ImprovementRepairedEventHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
