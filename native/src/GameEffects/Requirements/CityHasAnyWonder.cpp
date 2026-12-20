#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2375040
void CityHasAnyWonder::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2375180
// Linux XP2 RVA 0x2375200
CityHasAnyWonder::~CityHasAnyWonder() {
    m_OnBuildingConstructedHandle.Unsubscribe();
    m_OnBuildingDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2375030
const char* CityHasAnyWonder::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_ANY_WONDER";
}

// Linux XP2 RVA 0x23752d0
void CityHasAnyWonder::OnBuildingConstructed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x2375350
void CityHasAnyWonder::OnBuildingDestroyed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

} // namespace GameEffects::Requirements
