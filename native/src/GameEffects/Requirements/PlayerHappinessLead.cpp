#include "GameEffects/Requirements/PlayerHappinessLead.hpp"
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
#include "FixedPointT.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bb420
const char * PlayerHappinessLead::GetTypeName() { return "REQUIREMENT_PLAYER_HAPPINESS_LEAD"; }

// Linux XP2 RVA 0x23bb430
void PlayerHappinessLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bb7f0
// Linux XP2 RVA 0x23bb8e0
PlayerHappinessLead::~PlayerHappinessLead() {
    m_OnBuildingConstructedHandle.Unsubscribe();
    m_OnBuildingDestroyedHandle.Unsubscribe();
    m_OnBuildingPillagedHandle.Unsubscribe();
    m_OnDistrictConstructedHandle.Unsubscribe();
    m_OnDistrictDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bb900
RequirementState PlayerHappinessLead::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (!context->GetStats().GetNumCities() || !subject->GetStats().GetNumCities())
        return RequirementState::NotMet;
    const auto a = GameCore::FixedPoint(context->GetStats().GetOverallHappiness()) /
                   GameCore::FixedPoint(context->GetStats().GetNumCities());
    const auto b = GameCore::FixedPoint(subject->GetStats().GetOverallHappiness()) /
                   GameCore::FixedPoint(subject->GetStats().GetNumCities());
    if (!(a > GameCore::FixedPoint(0) || b > GameCore::FixedPoint(0))) return RequirementState::NotMet;
    const int delta = (a - b).AsInt();
    if (std::abs(delta) < m_MinimumDelta) return RequirementState::NotMet;
    const bool met = m_HappinessRatio > 0
        ? b >= a * GameCore::FixedPoint(m_HappinessRatio)
        : a >= b * GameCore::FixedPoint(-m_HappinessRatio);
    return met ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
