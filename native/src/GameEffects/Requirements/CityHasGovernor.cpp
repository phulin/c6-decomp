#include "GameEffects/Requirements/CityHasGovernor.hpp"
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

// Linux XP2 RVA 0x23b1140
void CityHasGovernor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b1360
// Linux XP2 RVA 0x23b1410
CityHasGovernor::~CityHasGovernor() {
    m_OnGovernorEstablished.Unsubscribe();
    m_OnGovernorAssigned.Unsubscribe();
    m_OnGovernorRemoved.Unsubscribe();
}

// Linux XP2 RVA 0x23b1130
const char* CityHasGovernor::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_GOVERNOR";
}

// Linux XP2 RVA 0x23b14c0
void CityHasGovernor::OnGovernorEstablished(
    const GameCore::Governor::Instance *,
    const GameCore::City::Instance * city) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23b1540
void CityHasGovernor::OnGovernorAssigned(
    const GameCore::Governor::Instance *,
    const GameCore::City::Instance * city) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23b15c0
void CityHasGovernor::OnGovernorRemoved(
    const GameCore::Governor::Instance *,
    const GameCore::City::Instance * city) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23b1430
RequirementState CityHasGovernor::Test() {
    auto* view = GetSubject()->TryQueryInterface<ICityInterface>();
    if (!view) view = GetContext()->QueryInterface<ICityInterface>();
    auto* city = view ? view->EditCity() : nullptr;
    if (!city) return RequirementState::NotMet;
    const auto& owner = GameCore::Context::Globals::GetPlayer(city->GetOwner());
    const auto* governor = GameCore::Player::Governors::Get(owner).GetAssignedGovernor(city);
    if (!governor || (!governor->IsEstablished() && m_Established)) return RequirementState::NotMet;
    return RequirementState::Met;
}

} // namespace GameEffects::Requirements
