#include "GameEffects/Requirements/CityHasXFeatureType.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b23e0
const char * CityHasXFeatureType::GetTypeName() { return "REQUIREMENT_CITY_HAS_X_FEATURE_TYPE"; }

// Linux XP2 RVA 0x23b23f0
void CityHasXFeatureType::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b2600
// Linux XP2 RVA 0x23b2680
CityHasXFeatureType::~CityHasXFeatureType() {
    m_OnCityConqueredHandle.Unsubscribe();
    m_OnPlotAnnexedHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
