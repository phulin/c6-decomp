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

} // namespace GameEffects::Requirements
