#include "GameEffects/Requirements/PlayerPeacefulOnContinent.hpp"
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

// Linux XP2 RVA 0x23c24e0
const char * PlayerPeacefulOnContinent::GetTypeName() { return "REQUIREMENT_PLAYER_PEACEFUL_ON_CONTINENT"; }

// Linux XP2 RVA 0x23c24f0
void PlayerPeacefulOnContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
