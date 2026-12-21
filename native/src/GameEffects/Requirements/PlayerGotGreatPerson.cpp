#include "GameEffects/Requirements/PlayerGotGreatPerson.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bb0b0
void PlayerGotGreatPerson::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bb240
// Linux XP2 RVA 0x23bb2a0
PlayerGotGreatPerson::~PlayerGotGreatPerson() {
    m_OnGreatPersonGainedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bb0a0
const char* PlayerGotGreatPerson::GetTypeName() {
    return "REQUIREMENT_PLAYER_GOT_GREAT_PERSON";
}

// Linux XP2 RVA 0x23bb2c0
RequirementState PlayerGotGreatPerson::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto a = context->GetStats().GetNumGreatPeopleEarned();
    const auto b = subject->GetStats().GetNumGreatPeopleEarned();
    if (a <= 0 && b <= 0) return RequirementState::NotMet;
    const auto delta = static_cast<unsigned>(a) - b;
    const int magnitude = static_cast<int>(static_cast<int>(delta) < 0 ? 0u - delta : delta);
    if (magnitude < m_MinimumDelta) return RequirementState::NotMet;
    const bool met = m_GreatPersonRatio > 0 ? b >= a * m_GreatPersonRatio : a >= -(b * m_GreatPersonRatio);
    return met ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
