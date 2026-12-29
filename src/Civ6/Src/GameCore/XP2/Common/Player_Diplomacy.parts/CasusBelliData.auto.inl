#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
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
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString CasusBelliData::toString() const {
    AutoVariableString text;
    text.sprintf("m_bHolyWar=%d, m_bReconquestWar=%d, m_bLiberationWar=%d, m_bProtectorateWar=%d, m_bColonialWar=%d, m_bTerritorialWar=%d, m_bGoldenAgeWar=%d, m_bRetributionWar=%d, m_bIdeologicalWar=%d",
        m_bHolyWar, m_bReconquestWar, m_bLiberationWar, m_bProtectorateWar, m_bColonialWar,
        m_bTerritorialWar, m_bGoldenAgeWar, m_bRetributionWar, m_bIdeologicalWar);
    return text;
}
}
