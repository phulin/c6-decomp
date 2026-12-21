#include "GameEffects/Requirements/CityHasGovernorWithXTitles.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Governors.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b1650
void CityHasGovernorWithXTitles::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b18e0
// Linux XP2 RVA 0x23b1990
CityHasGovernorWithXTitles::~CityHasGovernorWithXTitles() {
    m_OnGovernorEstablished.Unsubscribe();
    m_OnGovernorRemoved.Unsubscribe();
    m_OnGovernorPromoted.Unsubscribe();
}

// Linux XP2 RVA 0x23b1640
const char* CityHasGovernorWithXTitles::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_GOVERNOR_WITH_X_TITLES";
}

// Linux XP2 RVA 0x23b1b50
void CityHasGovernorWithXTitles::OnGovernorPromoted(const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes) {
    Invalidate();
}

// Linux XP2 RVA 0x23b1a50
void CityHasGovernorWithXTitles::OnGovernorEstablished(
    const GameCore::Governor::Instance *,
    const GameCore::City::Instance * city) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23b1ad0
void CityHasGovernorWithXTitles::OnGovernorRemoved(
    const GameCore::Governor::Instance *,
    const GameCore::City::Instance * city) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23b19b0
RequirementState CityHasGovernorWithXTitles::Test() {
    auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view) view = GetContext()->QueryInterface<ICityInterface>();
    auto* city = view ? view->EditCity() : nullptr;
    if (!city) return RequirementState::NotMet;
    const auto& owner = GameCore::Context::Globals::GetPlayer(city->GetOwner());
    const auto* governor = GameCore::Player::Governors::Get(owner).GetAssignedGovernor(city);
    if (!governor || (!governor->IsEstablished() && m_Established)) return RequirementState::NotMet;
    return governor->GetNumTitles() >= m_Amount
        ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
