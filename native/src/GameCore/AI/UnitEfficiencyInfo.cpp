#include "FixedPointT.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/AI/UnitEfficiencyInfo.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffb550
UnitEfficiencyInfo::UnitEfficiencyInfo()
    : UnitType(UnitTypes{-1}), IsObsolete(false), NumInUse(0),
      MaintenainceResource(ResourceTypes{-1}), NumResourceNeeded(0) {}

} // namespace GameCore::AI
