#include "GameEffects/Requirements/UnitDeathXTurnsAgo.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396530
void UnitDeathXTurnsAgo::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
