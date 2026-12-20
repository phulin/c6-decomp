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

} // namespace GameEffects::Requirements
