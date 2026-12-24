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

} // namespace GameCore::Player
