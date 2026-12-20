#include "GameEffects/Requirements/CityHasXPopulation.hpp"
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

// Linux XP2 RVA 0x23b2830
const char * CityHasXPopulation::GetTypeName() { return "REQUIREMENT_CITY_HAS_X_POPULATION"; }

// Linux XP2 RVA 0x23b2840
void CityHasXPopulation::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b2980
// Linux XP2 RVA 0x23b29e0
CityHasXPopulation::~CityHasXPopulation() {
    m_OnCityPopulationChangedHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
