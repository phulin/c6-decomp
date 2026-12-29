#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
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
