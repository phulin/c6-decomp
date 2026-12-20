#include "GameEffects/Requirements/CombatResultsDefenderIsDistrict.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377fd0
const char * CombatResultsDefenderIsDistrict::GetTypeName() { return "REQUIREMENT_COMBAT_RESULTS_DEFENDER_IS_DISTRICT"; }

// Linux XP2 RVA 0x2377fe0
void CombatResultsDefenderIsDistrict::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
