#include "GameEffects/Requirements/CityHasXTerrainType.hpp"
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

// Linux XP2 RVA 0x23b3070
const char * CityHasXTerrainType::GetTypeName() { return "REQUIREMENT_CITY_HAS_X_TERRAIN_TYPE"; }

// Linux XP2 RVA 0x23b3080
void CityHasXTerrainType::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b32c0
// Linux XP2 RVA 0x23b3340
CityHasXTerrainType::~CityHasXTerrainType() {
    m_OnCityConqueredHandle.Unsubscribe();
    m_OnPlotAnnexedHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
