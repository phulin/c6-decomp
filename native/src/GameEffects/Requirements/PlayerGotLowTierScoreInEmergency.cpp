#include "GameEffects/Requirements/PlayerGotLowTierScoreInEmergency.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f2fd0
const char * PlayerGotLowTierScoreInEmergency::GetTypeName() { return "REQUIREMENT_PLAYER_GOT_LOW_TIER_SCORE_IN_EMERGENCY"; }

// Linux XP2 RVA 0x23f2fe0
void PlayerGotLowTierScoreInEmergency::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
