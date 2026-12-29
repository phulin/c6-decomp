#pragma once

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"

// Linux XP2 RVA 0x2a523f0
inline int GameCore::Pathfinder::Instance::xRange(int x) {
    if (m_bWrapX) {
        if (x < 0) {
            x %= m_iColumns;
            x += m_iColumns;
        } else if (x >= m_iColumns) {
            x %= m_iColumns;
        }
    }
    return x;
}

// Linux XP2 RVA 0x2a523c0
inline int GameCore::Pathfinder::Instance::yRange(int y) {
    if (m_bWrapY) {
        if (y < 0) {
            y %= m_iRows;
            y += m_iRows;
        } else if (y >= m_iRows) {
            y %= m_iRows;
        }
    }
    return y;
}

// Linux XP2 RVA 0x2a521f0
inline bool GameCore::Pathfinder::Instance::isValid(int x, int y) {
    if (x < 0 || x >= m_iColumns || y < 0 || y >= m_iRows) return false;
    return true;
}
