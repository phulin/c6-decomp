#include "GameCore/AI/UnitEfficiencyInfo.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1ff8680
UnitEfficiencyInfo::~UnitEfficiencyInfo() = default;

// Linux XP2 RVA 0x1ffb0c0
UnitEfficiencyInfo::UnitEfficiencyInfo(GameCore::AI::UnitEfficiencyInfo &&) = default;

// Linux XP2 RVA 0x1ffb550
UnitEfficiencyInfo::UnitEfficiencyInfo() {
    UnitType = UnitTypes{-1};
    IsObsolete = false;
    NumInUse = 0;
    MaintenainceResource = ResourceTypes{-1};
    NumResourceNeeded = 0;
}

// Linux XP2 RVA 0x2134660
UnitEfficiencyInfo::UnitEfficiencyInfo(const GameCore::AI::UnitEfficiencyInfo &) = default;

// Linux XP2 RVA 0x21c2090
GameCore::AI::UnitEfficiencyInfo & UnitEfficiencyInfo::operator=(GameCore::AI::UnitEfficiencyInfo &&) = default;

// Linux XP2 RVA 0x21c2b10
GameCore::AI::UnitEfficiencyInfo & UnitEfficiencyInfo::operator=(const GameCore::AI::UnitEfficiencyInfo &) = default;

} // namespace GameCore::AI
