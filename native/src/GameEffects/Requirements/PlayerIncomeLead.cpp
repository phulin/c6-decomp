#include "GameEffects/Requirements/PlayerIncomeLead.hpp"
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

// Linux XP2 RVA 0x2385970
const char * PlayerIncomeLead::GetTypeName() { return "REQUIREMENT_PLAYER_INCOME_LEAD"; }

// Linux XP2 RVA 0x2385980
void PlayerIncomeLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2385b20
// Linux XP2 RVA 0x2385b80
PlayerIncomeLead::~PlayerIncomeLead() {
    m_OnTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2385da0
void PlayerIncomeLead::OnTurnStarted(const GameCore::Player::Instance * player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements
