#include "GameCore/AI/DistrictDefenses.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2006820
DistrictDefenses::DistrictDefenses() = default;

// Linux XP2 RVA 0x20068e0
DistrictDefenses::DistrictDefenses(GameCore::AI::DistrictDefenses &&) noexcept = default;

// Linux XP2 RVA 0x216fb20
DistrictDefenses::DistrictDefenses(const GameCore::AI::DistrictDefenses &) = default;

} // namespace GameCore::AI
