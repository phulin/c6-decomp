#include "GameCore/Game/TempArchaeologicalRecord.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x29611a0
TempArchaeologicalRecord::TempArchaeologicalRecord(int iPriority, int iMomentIndex)
    : m_iPriority(iPriority), m_iMomentIndex(iMomentIndex) {}

// Linux XP2 RVA 0x2963860
TempArchaeologicalRecord::TempArchaeologicalRecord()
    : m_iPriority(0), m_iMomentIndex(-1) {}

} // namespace GameCore::Game
