#include "GameEffects/Requirements/PlayerMountainCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c0e60
const char * PlayerMountainCities::GetTypeName() { return "REQUIREMENT_PLAYER_MOUNTAIN_CITIES"; }

// Linux XP2 RVA 0x23c0e70
void PlayerMountainCities::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
