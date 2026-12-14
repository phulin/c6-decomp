#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Game {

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

} // namespace GameCore::Game
