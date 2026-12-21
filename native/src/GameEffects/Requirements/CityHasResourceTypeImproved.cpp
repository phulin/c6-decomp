#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Resources.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23767e0
void CityHasResourceTypeImproved::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2376cc0
// Linux XP2 RVA 0x2376e30
CityHasResourceTypeImproved::~CityHasResourceTypeImproved() {
    m_OnPlayerResourcesChangedHandle.Unsubscribe();
    m_OnPlotAnnexedHandle.Unsubscribe();
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
    m_ImprovementPillagedEventHandle.Unsubscribe();
    m_ImprovementRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23767d0
const char* CityHasResourceTypeImproved::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_RESOURCE_TYPE_IMPROVED";
}

// Linux XP2 RVA 0x2376e50
RequirementState CityHasResourceTypeImproved::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (view) {
        if (const auto* city = view->GetCity()) {
            if (city->GetResources().CountLocalResourceTypes(m_ResourceType, true) > 0)
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2376f20
void CityHasResourceTypeImproved::OnCityChanged(const CityReference& city) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view || !city) return;
    const auto* subject = view->GetCity();
    if (subject && subject->GetID() == city->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements
