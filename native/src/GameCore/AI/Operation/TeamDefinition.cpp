#include "Types/VectorLifetime.inl"
#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include "GameCore/AI/Operation/TeamRequirement.hpp"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215ce90
TeamDefinition::TeamDefinition()
    : MinUnits(-1), MaxUnits(-1), StrengthAdvantage(0), OngoingStrengthAdvantage(0),
      SafeRallyPoint(false), ConditionHash(UINT32_MAX) {}

} // namespace GameCore::AI::Operation
