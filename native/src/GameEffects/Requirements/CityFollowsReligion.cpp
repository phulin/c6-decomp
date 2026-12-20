#include "GameEffects/Requirements/CityFollowsReligion.hpp"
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

// Linux XP2 RVA 0x2374d70
const char * CityFollowsReligion::GetTypeName() { return "REQUIREMENT_CITY_FOLLOWS_RELIGION"; }

// Linux XP2 RVA 0x2374d80
void CityFollowsReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
