#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerIsSharingInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameEffects/Requirements/PlayerIsSharingInfo.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bfe20
void PlayerIsSharingInfo::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c0240
// Linux XP2 RVA 0x23c03b0
PlayerIsSharingInfo::~PlayerIsSharingInfo() {
    m_OnOpenBordersEstablished.Unsubscribe();
    m_OnOpenBordersEnded.Unsubscribe();
    m_OnDelegationEstablished.Unsubscribe();
    m_OnDelegationEnded.Unsubscribe();
    m_OnEmbassyEstablished.Unsubscribe();
    m_OnEmbassyEnded.Unsubscribe();
    m_OnFriendshipEstablished.Unsubscribe();
    m_OnFriendshipEnded.Unsubscribe();
}

// Linux XP2 RVA 0x23bfe10
const char* PlayerIsSharingInfo::GetTypeName() {
    return "REQUIREMENT_PLAYER_IS_SHARING_INFO";
}

// Linux XP2 RVA 0x23bfe30
bool PlayerIsSharingInfo::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_bSharingInfoWell = args.GetBooleanValue("SharingInfoWell", true);
    // Linux XP2 RVA 0x2415200
    const auto callback = [this](const GameCore::Player::Instance* first,
                                 const GameCore::Player::Instance* second) {
        GameEffects::PlayerReference receiver = const_cast<GameCore::Player::Instance*>(first);
        GameEffects::PlayerReference granter = const_cast<GameCore::Player::Instance*>(second);
        OnUpdate(receiver, granter);
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnOpenBordersEstablished = signals.OnOpenBordersDeclared.Subscribe(callback);
    m_OnOpenBordersEnded = signals.OnOpenBordersEnded.Subscribe(callback);
    m_OnDelegationEstablished = signals.OnDelegationEstablished.Subscribe(callback);
    m_OnDelegationEnded = signals.OnDelegationEnded.Subscribe(callback);
    m_OnEmbassyEstablished = signals.OnEmbassyEstablished.Subscribe(callback);
    m_OnEmbassyEnded = signals.OnEmbassyEnded.Subscribe(callback);
    m_OnFriendshipEstablished = signals.OnFriendshipDeclared.Subscribe(callback);
    m_OnFriendshipEnded = signals.OnFriendshipEnded.Subscribe(callback);
    return true;
}

// Linux XP2 RVA 0x23c03d0
RequirementState PlayerIsSharingInfo::Test() {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner && target) {
        const auto* context = owner->GetPlayer();
        const auto* subject = target->GetPlayer();
        if (context && subject) {
            int count = context->GetDiplomacy().HasDeclaredFriendship(subject->GetID());
            if (context->GetDiplomacy().HasOpenBordersFrom(subject->GetID())) ++count;
            count += context->GetDiplomacy().HasDelegationAt(subject->GetID());
            count += context->GetDiplomacy().HasEmbassyAt(subject->GetID());
            count += subject->GetDiplomacy().HasDelegationAt(context->GetID());
            count += subject->GetDiplomacy().HasEmbassyAt(context->GetID());
            if (m_bSharingInfoWell && count > 2) return RequirementState::Met;
            if (!m_bSharingInfoWell && count <= 1) return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c0550
void PlayerIsSharingInfo::OnUpdate(const GameEffects::PlayerReference& first,
                                   const GameEffects::PlayerReference& second) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (!context || !subject) return;
    const auto context_id = context->GetID();
    const auto subject_id = subject->GetID();
    const auto first_id = first->GetID();
    const auto second_id = second->GetID();
    if ((context_id == first_id && subject_id == second_id) ||
        (subject_id == first_id && context_id == second_id))
        Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSharingInfo>> autoregPlayerIsSharingInfo;
}
