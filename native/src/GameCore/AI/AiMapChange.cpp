#include "GameCore/AI/AiMapChange.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21d6af0
AiMapChange::AiMapChange()
    : PlotIndex(-1),
      AddedWonder(GameCore::BuildingTypes::NO_BUILDING),
      AddedDistrict(GameCore::DistrictTypes::NO_DISTRICT),
      AddedImprovement(GameCore::ImprovementTypes::NO_IMPROVEMENT) {}

} // namespace GameCore::AI
