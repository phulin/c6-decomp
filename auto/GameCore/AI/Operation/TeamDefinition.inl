#pragma once
#include "GameCore/AI/Operation/TeamDefinition.hpp"
namespace GameCore::AI::Operation {
inline TeamDefinition::TeamDefinition()
    : MinUnits(-1), MaxUnits(-1), StrengthAdvantage(0), OngoingStrengthAdvantage(0),
      SafeRallyPoint(false), ConditionHash(UINT32_MAX) {}
}
