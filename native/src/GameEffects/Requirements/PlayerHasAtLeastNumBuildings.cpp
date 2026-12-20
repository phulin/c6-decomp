#include "GameEffects/Requirements/PlayerHasAtLeastNumBuildings.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237f540
void PlayerHasAtLeastNumBuildings::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
