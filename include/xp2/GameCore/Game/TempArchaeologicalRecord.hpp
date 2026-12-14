#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

class TempArchaeologicalRecord {
public:
    // XP2 declaration 0x29611a0
    TempArchaeologicalRecord(int iPriority, int iMomentIndex);
    // XP2 declaration 0x2963860
    TempArchaeologicalRecord();
private:
    int m_iPriority;  // 0x0
    int m_iMomentIndex;  // 0x4
};

} // namespace xp2::GameCore::Game
