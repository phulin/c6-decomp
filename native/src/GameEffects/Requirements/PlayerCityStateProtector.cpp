#include "GameEffects/Requirements/PlayerCityStateProtector.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerIsSuzerainOfX.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237c360
const char * PlayerCityStateProtector::GetTypeName() { return "REQUIREMENT_PLAYER_CITY_STATE_PROTECTOR"; }

// Linux XP2 RVA 0x237c370
void PlayerCityStateProtector::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237c560
// Linux XP2 RVA 0x237c5c0
PlayerCityStateProtector::~PlayerCityStateProtector() {
    m_OnTurnStartedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237c6a0
void PlayerCityStateProtector::OnTurnStarted(const GameEffects::PlayerReference player) {
    const auto* context = SimpleRequirement::GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x237c5e0
RequirementState PlayerCityStateProtector::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == subject->GetID()) return RequirementState::NotMet;
    const int count = context->GetStats().GetMetCityStateWarCounts(subject->GetID());
    if (!m_bNoLowerBound && count < m_iLowerBound) return RequirementState::NotMet;
    if (!m_bNoUpperBound && count > m_iUpperBound) return RequirementState::NotMet;
    return RequirementState::Met;
}

} // namespace GameEffects::Requirements
