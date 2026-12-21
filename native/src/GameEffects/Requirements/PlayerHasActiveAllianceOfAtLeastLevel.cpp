#include "GameEffects/Requirements/PlayerHasActiveAllianceOfAtLeastLevel.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bbc80
const char * PlayerHasActiveAllianceOfAtLeastLevel::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_ACTIVE_ALLIANCE_OF_AT_LEAST_LEVEL"; }

// Linux XP2 RVA 0x23bbc90
void PlayerHasActiveAllianceOfAtLeastLevel::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bbbb0
// Linux XP2 RVA 0x23bbc60
PlayerHasActiveAllianceOfAtLeastLevel::~PlayerHasActiveAllianceOfAtLeastLevel() {
    m_OnAllianceEndedHandle.Unsubscribe();
    m_OnAllianceDeclaredHandle.Unsubscribe();
    m_OnAllianceLeveledHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bbef0
RequirementState PlayerHasActiveAllianceOfAtLeastLevel::Test() {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (!subject) return RequirementState::NotMet;
    for (auto id : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (subject->GetDiplomacy().GetAllianceLevelWithPlayer(id) >= m_Level &&
            subject->GetDiplomacy().HasAllied(id)) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
