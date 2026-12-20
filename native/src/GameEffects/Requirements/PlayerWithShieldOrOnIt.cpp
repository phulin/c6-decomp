#include "GameEffects/Requirements/PlayerWithShieldOrOnIt.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23895d0
void PlayerWithShieldOrOnIt::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2389840
GameEffects::RequirementState PlayerWithShieldOrOnIt::Test() { return GameEffects::RequirementState::Met; }

// Linux XP2 RVA 0x23897a0
// Linux XP2 RVA 0x2389820
PlayerWithShieldOrOnIt::~PlayerWithShieldOrOnIt() {
    m_OnDealEnactedHandle.Unsubscribe();
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23895c0
const char* PlayerWithShieldOrOnIt::GetTypeName() {
    return "REQUIREMENT_PLAYER_WITH_SHIELD_OR_ON_IT";
}

} // namespace GameEffects::Requirements
