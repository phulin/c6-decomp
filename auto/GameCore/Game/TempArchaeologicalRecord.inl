#pragma once
#include "GameCore/Game/TempArchaeologicalRecord.hpp"
namespace GameCore::Game {
inline TempArchaeologicalRecord::TempArchaeologicalRecord(int iPriority, int iMomentIndex)
    : m_iPriority(iPriority), m_iMomentIndex(iMomentIndex) {}
}
namespace GameCore::Game {
inline TempArchaeologicalRecord::TempArchaeologicalRecord()
    : m_iPriority(0), m_iMomentIndex(-1) {}
}
