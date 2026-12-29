#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
namespace GameCore::Player {
inline CultureBombTrigger::CultureBombTrigger()
    : m_eBuilding(BuildingTypes(-1)), m_eDistrict(DistrictTypes(-1)),
      m_eImprovement(ImprovementTypes(-1)), m_bCapturesOwnedTerritory(true) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString CultureBombTrigger::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Building: %d, District: %d, Improvement: %d, CapturesOwnedTerritory: %d",
        m_eBuilding, m_eDistrict, m_eImprovement, m_bCapturesOwnedTerritory);
    return text;
}
}
