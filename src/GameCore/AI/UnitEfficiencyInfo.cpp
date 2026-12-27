#include "FixedPointT.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/AI/UnitEfficiencyInfo.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffb550
UnitEfficiencyInfo::UnitEfficiencyInfo()
    : UnitType(static_cast<UnitTypes>(-1)), IsObsolete(false), NumInUse(0),
      MaintenainceResource(static_cast<ResourceTypes>(-1)), NumResourceNeeded(0) {}

} // namespace GameCore::AI
