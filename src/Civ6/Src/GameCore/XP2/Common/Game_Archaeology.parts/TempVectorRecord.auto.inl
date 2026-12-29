#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
namespace GameCore::Game {
inline TempVectorRecord::TempVectorRecord(int iMapIndex, int iPriority, int iMomentIndex)
    : m_iMapIndex(iMapIndex), m_iPriority(iPriority), m_iMomentIndex(iMomentIndex) {}
}
