#include "GameCore/Player/CultureBombTrigger.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a81340
CultureBombTrigger::CultureBombTrigger()
    : m_eBuilding(BuildingTypes(-1)), m_eDistrict(DistrictTypes(-1)),
      m_eImprovement(ImprovementTypes(-1)), m_bCapturesOwnedTerritory(true) {}

// Linux XP2 RVA 0x2a81b80
AutoVariableString CultureBombTrigger::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Building: %d, District: %d, Improvement: %d, CapturesOwnedTerritory: %d",
        m_eBuilding, m_eDistrict, m_eImprovement, m_bCapturesOwnedTerritory);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7cfd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CultureBombTrigger & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
