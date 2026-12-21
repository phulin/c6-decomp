#include "GameEffects/Requirements/PlayerStandingArmyLead.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2388e10
void PlayerStandingArmyLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2389290
void PlayerStandingArmyLead::OnUnitChanged() { Invalidate(); }

// Linux XP2 RVA 0x23890e0
// Linux XP2 RVA 0x2389190
PlayerStandingArmyLead::~PlayerStandingArmyLead() {
    m_OnUnitCreatedHandle.Unsubscribe();
    m_OnUnitPromotionEarnedHandle.Unsubscribe();
    m_OnUnitDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2388e00
const char* PlayerStandingArmyLead::GetTypeName() {
    return "REQUIREMENT_PLAYER_STANDING_ARMY_LEAD";
}

// Linux XP2 RVA 0x23891b0
RequirementState PlayerStandingArmyLead::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto a = context->GetStats().GetMilitaryStrength(GameCore::DomainTypes::DOMAIN_LAND, true);
    const auto b = subject->GetStats().GetMilitaryStrength(GameCore::DomainTypes::DOMAIN_LAND, true);
    if (a <= 0 && b <= 0) return RequirementState::NotMet;
    const auto delta = static_cast<unsigned>(a) - b;
    const int magnitude = static_cast<int>(static_cast<int>(delta) < 0 ? 0u - delta : delta);
    if (magnitude < m_MinimumDelta) return RequirementState::NotMet;
    const bool met = m_StrengthRatio > 0 ? b >= a * m_StrengthRatio : a >= -(b * m_StrengthRatio);
    return met ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
