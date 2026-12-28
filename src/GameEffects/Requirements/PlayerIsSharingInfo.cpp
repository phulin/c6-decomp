#include "GameEffects/Requirements/PlayerIsSharingInfo.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/RequirementParameters.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsSharingInfo.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSharingInfo>> autoregPlayerIsSharingInfo;
}
