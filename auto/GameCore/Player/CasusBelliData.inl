#pragma once
#include "GameCore/Player/CasusBelliData.hpp"
namespace GameCore::Player {
inline CasusBelliData::CasusBelliData()
    : m_bHolyWar(false),
      m_bReconquestWar(false),
      m_bLiberationWar(false),
      m_bProtectorateWar(false),
      m_bColonialWar(false),
      m_bTerritorialWar(false),
      m_bGoldenAgeWar(false),
      m_bRetributionWar(false),
      m_bIdeologicalWar(false) {}
}
