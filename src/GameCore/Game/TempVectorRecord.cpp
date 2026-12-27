#include "GameCore/Game/TempVectorRecord.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2961340
TempVectorRecord::TempVectorRecord(int iMapIndex, int iPriority, int iMomentIndex)
    : m_iMapIndex(iMapIndex), m_iPriority(iPriority), m_iMomentIndex(iMomentIndex) {}

} // namespace GameCore::Game
