#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
namespace GameCore::Game {
inline TempArchaeologicalRecord::TempArchaeologicalRecord(int iPriority, int iMomentIndex)
    : m_iPriority(iPriority), m_iMomentIndex(iMomentIndex) {}
}
namespace GameCore::Game {
inline TempArchaeologicalRecord::TempArchaeologicalRecord()
    : m_iPriority(0), m_iMomentIndex(-1) {}
}
