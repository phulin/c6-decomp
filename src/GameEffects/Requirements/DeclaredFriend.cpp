#include "GameEffects/Requirements/DeclaredFriend.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "au/GameEffects/Requirements/DeclaredFriend.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23783d0
void DeclaredFriend::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2378520
// Linux XP2 RVA 0x23785a0
DeclaredFriend::~DeclaredFriend() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
    m_OnDeclaredFriendHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23783c0
const char* DeclaredFriend::GetTypeName() {
    return "REQUIREMENT_DECLARED_FRIEND";
}

// Linux XP2 RVA 0x2378650
void DeclaredFriend::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject && subject->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23786a0
void DeclaredFriend::OnDeclareFriendship(const GameEffects::PlayerReference & playerA,
                                         const GameEffects::PlayerReference & playerB) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        const auto* contextPlayer = context->GetPlayer();
        const auto* subjectPlayer = subject->GetPlayer();
        if (contextPlayer != subjectPlayer &&
            (contextPlayer == playerA || contextPlayer == playerB) &&
            (subjectPlayer == playerA || subjectPlayer == playerB))
            Invalidate();
    }
}

// Linux XP2 RVA 0x23785c0
RequirementState DeclaredFriend::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        const auto* owner = context->GetPlayer();
        const auto* player = subject->GetPlayer();
        GameCore::Context::Globals::GetMap();
        owner->GetID();
        if (player->GetDiplomacy().HasDeclaredFriendship(owner->GetID()))
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23783e0
bool DeclaredFriend::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x23feed0
        [this](GameCore::Player::Instance* const& player) {
            OnPlayerTurnStart(player);
        });
    m_OnDeclaredFriendHandle = signals.OnFriendshipDeclared.Subscribe(
        // Linux XP2 RVA 0x23fefb0
        [this](GameCore::Player::Instance* const& playerA, GameCore::Player::Instance* const& playerB) {
            OnDeclareFriendship(playerA, playerB);
        });
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/DeclaredFriend.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DeclaredFriend>> autoregDeclaredFriend;
}
