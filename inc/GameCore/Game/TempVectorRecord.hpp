#pragma once

#include "Libraries.hpp"

namespace GameCore::Game {

class TempVectorRecord {
public:
    int m_iMapIndex;
    int m_iPriority;
    int m_iMomentIndex;
    TempVectorRecord();
    // XP2 declaration 0x2961340
    TempVectorRecord(int iMapIndex, int iPriority, int iMomentIndex);
};

} // namespace GameCore::Game
