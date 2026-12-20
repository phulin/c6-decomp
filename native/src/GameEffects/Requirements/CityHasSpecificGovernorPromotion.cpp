#include "GameEffects/Requirements/CityHasSpecificGovernorPromotion.hpp"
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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b1fb0
void CityHasSpecificGovernorPromotion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b2190
// Linux XP2 RVA 0x23b2210
CityHasSpecificGovernorPromotion::~CityHasSpecificGovernorPromotion() {
    m_OnGovernorEstablished.Unsubscribe();
    m_OnGovernorRemoved.Unsubscribe();
}

// Linux XP2 RVA 0x23b1fa0
const char* CityHasSpecificGovernorPromotion::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_SPECIFIC_GOVERNOR_PROMOTION_TYPE";
}

// Linux XP2 RVA 0x23b22e0
void CityHasSpecificGovernorPromotion::OnGovernorEstablished(
    const GameCore::Governor::Instance *,
    const GameCore::City::Instance * city) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23b2360
void CityHasSpecificGovernorPromotion::OnGovernorRemoved(
    const GameCore::Governor::Instance *,
    const GameCore::City::Instance * city) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

} // namespace GameEffects::Requirements
