#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerIsSuzerain.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameEffects/Requirements/PlayerIsSuzerain.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c0610
const char * PlayerIsSuzerain::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SUZERAIN"; }

// Linux XP2 RVA 0x23c0620
void PlayerIsSuzerain::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c0630
bool PlayerIsSuzerain::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSuzerain>> autoregPlayerIsSuzerain;
}
