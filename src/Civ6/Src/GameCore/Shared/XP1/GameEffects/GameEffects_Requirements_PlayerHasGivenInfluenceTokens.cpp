#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasGivenInfluenceTokens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIsSuzerainOfX.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameEffects/Requirements/PlayerHasGivenInfluenceTokens.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bd270
const char * PlayerHasGivenInfluenceTokens::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_GIVEN_INFLUENCE_TOKENS"; }

// Linux XP2 RVA 0x23bd280
void PlayerHasGivenInfluenceTokens::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bd290
bool PlayerHasGivenInfluenceTokens::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_MinimumTokens = args.GetNumericValue("MinimumTokens", 0).AsInt();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerGaveInfluenceTokenEventHandle = signals.OnPlayerGaveInfluenceToken.Subscribe(
        [this](GameCore::Player::Instance * const & givingPlayer,
            GameCore::Player::Instance * const & recipientPlayer,
            int,
            GameCore::PlayerTypes,
            bool) {
            OnPlayerGaveInfluenceToken(givingPlayer, recipientPlayer);
        });
    return true;
}

// Linux XP2 RVA 0x23bd3c0
// Linux XP2 RVA 0x23bd420
PlayerHasGivenInfluenceTokens::~PlayerHasGivenInfluenceTokens() {
    m_OnPlayerGaveInfluenceTokenEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bd440
RequirementState PlayerHasGivenInfluenceTokens::Test() {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner && target) {
        const auto* context = owner->GetPlayer();
        const auto* subject = target->GetPlayer();
        if (context && subject &&
            context->GetInfluence().GetTokensReceived(subject->GetID()) >= m_MinimumTokens)
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bd4e0
void PlayerHasGivenInfluenceTokens::OnPlayerGaveInfluenceToken(
    const GameEffects::PlayerReference &,
    const GameEffects::PlayerReference & recipientPlayer) {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    if (owner) {
        const auto* context = owner->GetPlayer();
        if (context && context->GetID() == recipientPlayer->GetID()) Invalidate();
    }
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGivenInfluenceTokens>> autoregPlayerHasGivenInfluenceTokens;
}
