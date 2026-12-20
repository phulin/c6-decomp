#include "GameEffects/Requirements/CombatAttackerIsEmergencyMember.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b4570
const char * CombatAttackerIsEmergencyMember::GetTypeName() {
    return "REQUIREMENT_COMBAT_ATTACKER_IS_EMERGENCY_MEMBER";
}

// Linux XP2 RVA 0x23b4580
void CombatAttackerIsEmergencyMember::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
