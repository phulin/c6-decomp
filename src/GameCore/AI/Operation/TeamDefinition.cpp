#include "GameCore/AI/Operation/TeamDefinition.hpp"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215ce90
TeamDefinition::TeamDefinition()
    : MinUnits(-1), MaxUnits(-1), StrengthAdvantage(0), OngoingStrengthAdvantage(0),
      SafeRallyPoint(false), ConditionHash(UINT32_MAX) {}

// Linux XP2 RVA 0x2168ba0
TeamDefinition::TeamDefinition(GameCore::AI::Operation::TeamDefinition &&) = default;

// Linux XP2 RVA 0x2169260
TeamDefinition::TeamDefinition(const GameCore::AI::Operation::TeamDefinition &) = default;

} // namespace GameCore::AI::Operation
