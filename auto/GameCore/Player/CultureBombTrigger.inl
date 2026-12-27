#pragma once
#include "GameCore/Player/CultureBombTrigger.hpp"
namespace GameCore::Player {
inline CultureBombTrigger::CultureBombTrigger()
    : m_eBuilding(BuildingTypes(-1)), m_eDistrict(DistrictTypes(-1)),
      m_eImprovement(ImprovementTypes(-1)), m_bCapturesOwnedTerritory(true) {}
}
