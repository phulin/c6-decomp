#include "GameEffects/Requirements/CityFollowsPantheon.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2374b40
const char * CityFollowsPantheon::GetTypeName() { return "REQUIREMENT_CITY_FOLLOWS_PANTHEON"; }

// Linux XP2 RVA 0x2374b50
void CityFollowsPantheon::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
