#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
namespace GameCore::AI::Operation {
inline TeamDefinition::TeamDefinition()
    : MinUnits(-1), MaxUnits(-1), StrengthAdvantage(0), OngoingStrengthAdvantage(0),
      SafeRallyPoint(false), ConditionHash(UINT32_MAX) {}
}
