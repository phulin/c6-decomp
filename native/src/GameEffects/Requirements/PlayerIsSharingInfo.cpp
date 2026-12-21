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

} // namespace GameEffects::Requirements
