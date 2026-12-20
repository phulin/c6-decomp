#include "GameEffects/Requirements/CombatOtherPlayerIsHuman.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377d10
const char * CombatOtherPlayerIsHuman::GetTypeName() { return "REQUIREMENT_COMBAT_OTHER_PLAYER_IS_HUMAN"; }

// Linux XP2 RVA 0x2377d20
void CombatOtherPlayerIsHuman::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2377d30
bool CombatOtherPlayerIsHuman::OnInitialize(const GameEffects::RequirementParameters &) {
    return true;
}

// Linux XP2 RVA 0x2377d40
CombatOtherPlayerIsHuman::~CombatOtherPlayerIsHuman() = default;

} // namespace GameEffects::Requirements
