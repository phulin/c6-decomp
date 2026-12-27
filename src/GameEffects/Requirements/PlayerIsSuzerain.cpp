#include "GameEffects/Requirements/PlayerIsSuzerain.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerIsSuzerainOfX.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "au/GameEffects/Requirements/PlayerIsSuzerain.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c0610
const char * PlayerIsSuzerain::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SUZERAIN"; }

// Linux XP2 RVA 0x23c0620
void PlayerIsSuzerain::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c0630
bool PlayerIsSuzerain::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    auto & signals = parameters.GameEffects.GetSignals();
    m_OnPlayerGaveInfluenceTokenEventHandle = signals.OnPlayerGaveInfluenceToken.Subscribe(
        // Linux XP2 RVA 0x24153d0
        [this](GameCore::Player::Instance * const & givingPlayer,
            GameCore::Player::Instance * const & recipientPlayer,
            int,
            GameCore::PlayerTypes,
            bool) {
            OnPlayerGaveInfluenceToken(givingPlayer, recipientPlayer);
        });
    // Linux XP2 RVA 0x24154b0
    const auto onAllianceChanged = [this](const GameCore::Player::Instance * alliancePlayer,
        const GameCore::Player::Instance * otherPlayer,
        GameCore::AllianceTypes) {
        OnAllianceChanged(alliancePlayer->GetID(), otherPlayer->GetID());
    };
    m_OnAllianceEndedHandle = signals.OnAllianceEnded.Subscribe(onAllianceChanged);
    m_OnAllianceStartedHandle = signals.OnAllianceDeclared.Subscribe(onAllianceChanged);
    m_OnAllianceLeveledHandle = signals.OnAllianceLeveled.Subscribe(
        // Linux XP2 RVA 0x24155b0
        [this](GameCore::Player::Instance & alliancePlayer,
            GameCore::Player::Instance & otherPlayer,
            int) {
            OnAllianceChanged(alliancePlayer.GetID(), otherPlayer.GetID());
        });
    return true;
}

// Linux XP2 RVA 0x23c0870
// Linux XP2 RVA 0x23c0940
PlayerIsSuzerain::~PlayerIsSuzerain() {
    m_OnPlayerGaveInfluenceTokenEventHandle.Unsubscribe();
    m_OnAllianceEndedHandle.Unsubscribe();
    m_OnAllianceStartedHandle.Unsubscribe();
    m_OnAllianceLeveledHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c0960
RequirementState PlayerIsSuzerain::Test() {
    auto* ownerPlayerInterface = GetContext()->QueryInterface<IPlayerInterface>();
    auto* subjectPlayerInterface = GetSubject()->QueryInterface<IPlayerInterface>();
    if (ownerPlayerInterface != nullptr && subjectPlayerInterface != nullptr) {
        const auto* ownerPlayer = ownerPlayerInterface->GetPlayer();
        const auto* subjectPlayer = subjectPlayerInterface->GetPlayer();
        if (ownerPlayer != nullptr && subjectPlayer != nullptr && subjectPlayer->IsMajor()) {
            if (ownerPlayer->GetInfluence().GetSuzerain() != GameCore::PlayerTypes::NO_PLAYER &&
                (ownerPlayer->GetInfluence().GetSuzerain() == subjectPlayer->GetID() ||
                 GameCore::Game::DiplomaticRelations::Get().SharesSuzerain(
                     ownerPlayer->GetInfluence().GetSuzerain(), subjectPlayer->GetID()))) {
                return RequirementState::Met;
            }
            return RequirementState::NotMet;
        }
    }
    return RequirementState::NeverMet;
}

// Linux XP2 RVA 0x23c0a50
void PlayerIsSuzerain::OnPlayerGaveInfluenceToken(
    const GameEffects::PlayerReference &,
    const GameEffects::PlayerReference & recipientPlayer) {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    if (owner && owner->GetPlayerId() == recipientPlayer->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23c0aa0
void PlayerIsSuzerain::OnAllianceChanged(
    const GameCore::PlayerTypes a,
    const GameCore::PlayerTypes b) {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    if (context) {
        const auto* player = context->GetPlayer();
        if (player) {
            const auto suzerain = player->GetInfluence().GetSuzerain();
            if (suzerain == a || suzerain == b) Invalidate();
        }
    }
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsSuzerain.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSuzerain>> autoregPlayerIsSuzerain;
}
