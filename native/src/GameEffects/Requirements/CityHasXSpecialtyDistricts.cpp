#include "GameEffects/Requirements/CityHasXSpecialtyDistricts.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/District/Instance.hpp"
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

// Linux XP2 RVA 0x23b2ac0
const char * CityHasXSpecialtyDistricts::GetTypeName() { return "REQUIREMENT_CITY_HAS_X_SPECIALTY_DISTRICTS"; }

// Linux XP2 RVA 0x23b2ad0
void CityHasXSpecialtyDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Description("Checks the number of functioning (not pillaged) specialty districts a city contains is greater than or equal the provided amount.");
    info.Argument("Amount")
        .Description("The provided amount.")
        .ArgumentType("int")
        .DefaultValue("0");
    info.Argument("MustBeFunctioning")
        .Description("Require the district to be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x23b2e60
// Linux XP2 RVA 0x23b2f30
CityHasXSpecialtyDistricts::~CityHasXSpecialtyDistricts() {
    m_OnDistrictConstructedHandle.Unsubscribe();
    m_OnDistrictDestroyedHandle.Unsubscribe();
    m_OnDistrictPillagedHandle.Unsubscribe();
    m_OnDistrictRepairedHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
