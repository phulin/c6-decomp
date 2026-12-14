#include "GameCore/AI/AiMapChange.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21d6af0
AiMapChange::AiMapChange()
    : Location(PlotCoord::Default()), PlotIndex(-1), AddedWonder{-1}, AddedDistrict{-1}, AddedImprovement{-1} {}

// Linux XP2 RVA 0x21d6b90
AiMapChange::AiMapChange(AiMapChange&&) = default;

} // namespace GameCore::AI
