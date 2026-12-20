#include "GameEffects/Requirements/PlayerNotCompetingMinors.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerIsSuzerainOfX.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c1700
const char * PlayerNotCompetingMinors::GetTypeName() { return "REQUIREMENT_PLAYER_NOT_COMPETING_MINORS"; }

// Linux XP2 RVA 0x23c1710
void PlayerNotCompetingMinors::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
