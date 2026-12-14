#include "GameCore/AI/Operation/TeamRequirement.hpp"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x2169d00
TeamRequirement::TeamRequirement() {
    UnitTagHash = UnitRequirementHash = MinUnits = MaxUnits = -1;
    MinPercentage = 0;
    MaxPercentage = 1;
    ReconsiderUntilReady = false;
}

} // namespace GameCore::AI::Operation
