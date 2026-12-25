#include "GameCore/Player/CasusBelliData.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2acc2f0
CasusBelliData::CasusBelliData()
    : m_bHolyWar(false),
      m_bReconquestWar(false),
      m_bLiberationWar(false),
      m_bProtectorateWar(false),
      m_bColonialWar(false),
      m_bTerritorialWar(false),
      m_bGoldenAgeWar(false),
      m_bRetributionWar(false),
      m_bIdeologicalWar(false) {}

// Linux XP2 RVA 0x2ab8d10
AutoVariableString CasusBelliData::toString() const {
    AutoVariableString text;
    text.sprintf("m_bHolyWar=%d, m_bReconquestWar=%d, m_bLiberationWar=%d, m_bProtectorateWar=%d, m_bColonialWar=%d, m_bTerritorialWar=%d, m_bGoldenAgeWar=%d, m_bRetributionWar=%d, m_bIdeologicalWar=%d",
        m_bHolyWar, m_bReconquestWar, m_bLiberationWar, m_bProtectorateWar, m_bColonialWar,
        m_bTerritorialWar, m_bGoldenAgeWar, m_bRetributionWar, m_bIdeologicalWar);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab14e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CasusBelliData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
