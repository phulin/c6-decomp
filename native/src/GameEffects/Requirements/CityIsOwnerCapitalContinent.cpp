#include "GameEffects/Requirements/CityIsOwnerCapitalContinent.hpp"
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

// Linux XP2 RVA 0x2377270
const char * CityIsOwnerCapitalContinent::GetTypeName() { return "REQUIREMENT_CITY_IS_OWNER_CAPITAL_CONTINENT"; }

// Linux XP2 RVA 0x2377280
void CityIsOwnerCapitalContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2377360
// Linux XP2 RVA 0x23773c0
CityIsOwnerCapitalContinent::~CityIsOwnerCapitalContinent() {
    m_OnCapitalChangedHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
