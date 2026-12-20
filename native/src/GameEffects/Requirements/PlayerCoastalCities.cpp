#include "GameEffects/Requirements/PlayerCoastalCities.hpp"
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

// Linux XP2 RVA 0x23b8490
const char * PlayerCoastalCities::GetTypeName() { return "REQUIREMENT_PLAYER_COASTAL_CITIES"; }

// Linux XP2 RVA 0x23b84a0
void PlayerCoastalCities::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
