#include "GameCore/Player/CultureBombTrigger.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a81340
CultureBombTrigger::CultureBombTrigger()
    : m_eBuilding(BuildingTypes(-1)), m_eDistrict(DistrictTypes(-1)),
      m_eImprovement(ImprovementTypes(-1)), m_bCapturesOwnedTerritory(true) {}

} // namespace GameCore::Player
