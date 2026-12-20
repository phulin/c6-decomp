#include "GameEffects/Requirements/CombatResultsAttackingUnitHasTag.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377eb0
const char * CombatResultsAttackingUnitHasTag::GetTypeName() { return "REQUIREMENT_COMBAT_RESULTS_ATTACKING_UNIT_HAS_TAG"; }

// Linux XP2 RVA 0x2377ec0
void CombatResultsAttackingUnitHasTag::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
