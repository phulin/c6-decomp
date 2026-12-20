#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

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

} // namespace GameEffects::Requirements
