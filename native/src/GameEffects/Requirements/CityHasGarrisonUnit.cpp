#include "GameEffects/Requirements/CityHasGarrisonUnit.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b0cd0
const char * CityHasGarrisonUnit::GetTypeName() { return "REQUIREMENT_CITY_HAS_GARRISON_UNIT"; }

// Linux XP2 RVA 0x23b0ce0
void CityHasGarrisonUnit::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b0e50
// Linux XP2 RVA 0x23b0eb0
CityHasGarrisonUnit::~CityHasGarrisonUnit() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
