#include "GameEffects/Requirements/CityHasNationalPark.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2376590
const char * CityHasNationalPark::GetTypeName() { return "REQUIREMENT_CITY_HAS_NATIONAL_PARK"; }

// Linux XP2 RVA 0x23765a0
void CityHasNationalPark::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2376660
// Linux XP2 RVA 0x23766c0
CityHasNationalPark::~CityHasNationalPark() {
    m_OnNationalParkBuiltHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
