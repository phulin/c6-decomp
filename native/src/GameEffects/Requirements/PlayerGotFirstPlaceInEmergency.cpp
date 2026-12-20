#include "GameEffects/Requirements/PlayerGotFirstPlaceInEmergency.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f2e50
const char * PlayerGotFirstPlaceInEmergency::GetTypeName() { return "REQUIREMENT_PLAYER_GOT_FIRST_PLACE_IN_EMERGENCY"; }

// Linux XP2 RVA 0x23f2e60
void PlayerGotFirstPlaceInEmergency::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
