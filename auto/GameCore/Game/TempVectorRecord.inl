#pragma once
#include "GameCore/Game/TempVectorRecord.hpp"
namespace GameCore::Game {
inline TempVectorRecord::TempVectorRecord(int iMapIndex, int iPriority, int iMomentIndex)
    : m_iMapIndex(iMapIndex), m_iPriority(iPriority), m_iMomentIndex(iMomentIndex) {}
}
