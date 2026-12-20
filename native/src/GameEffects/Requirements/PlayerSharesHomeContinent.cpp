#include "GameEffects/Requirements/PlayerSharesHomeContinent.hpp"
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

// Linux XP2 RVA 0x23c2ed0
const char * PlayerSharesHomeContinent::GetTypeName() { return "REQUIREMENT_PLAYER_SHARES_HOME_CONTINENT"; }

// Linux XP2 RVA 0x23c2ee0
void PlayerSharesHomeContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
