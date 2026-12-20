#include "GameEffects/Requirements/PlayerHasCityOnEmergencyPlotContinent.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bc7f0
const char * PlayerHasCityOnEmergencyPlotContinent::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_CITY_ON_EMERGENCY_PLOT_CONTINENT"; }

// Linux XP2 RVA 0x23bc800
void PlayerHasCityOnEmergencyPlotContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
