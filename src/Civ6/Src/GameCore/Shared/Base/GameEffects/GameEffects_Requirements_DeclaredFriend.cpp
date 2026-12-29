#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_DeclaredFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DeclaredFriend>> autoregDeclaredFriend;
}
