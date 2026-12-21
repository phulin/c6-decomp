#include "GameEffects/Requirements/PlayerFavorLead.hpp"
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
#include "GameCore/Player/Congress.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f2af0
const char * PlayerFavorLead::GetTypeName() { return "REQUIREMENT_PLAYER_FAVOR_LEAD"; }

// Linux XP2 RVA 0x23f2b00
void PlayerFavorLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f2ca0
// Linux XP2 RVA 0x23f2d00
PlayerFavorLead::~PlayerFavorLead() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23f2e00
void PlayerFavorLead::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* context = SimpleRequirement::GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23f2d20
RequirementState PlayerFavorLead::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->EditPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->EditPlayer();
    const auto a = GameCore::Player::Congress::Get(context->GetID()).GetDiplomaticFavor();
    const auto b = GameCore::Player::Congress::Get(subject->GetID()).GetDiplomaticFavor();
    if (a <= 0 && b <= 0) return RequirementState::NotMet;
    const auto delta = static_cast<long long>(a) - static_cast<long long>(b);
    if ((delta < 0 ? -delta : delta) < m_MinimumDelta) return RequirementState::NotMet;
    const bool met = m_Ratio > 0 ? b >= a * m_Ratio : a >= -(b * m_Ratio);
    return met ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
