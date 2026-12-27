#pragma once

#include "Libraries.hpp"

namespace GameCore::Game {

class TempArchaeologicalRecord {
public:
    int m_iPriority;
    int m_iMomentIndex;
    // XP2 declaration 0x2963860
    TempArchaeologicalRecord();
    // XP2 declaration 0x29611a0
    TempArchaeologicalRecord(int iPriority, int iMomentIndex);
};

} // namespace GameCore::Game
