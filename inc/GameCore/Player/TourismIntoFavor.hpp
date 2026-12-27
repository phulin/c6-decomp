#pragma once

#include "Libraries.hpp"

class AutoVariableString;

namespace GameCore::Player {

class TourismIntoFavor {
public:
    int m_iTourism;
    int m_iFavor;
    // XP2 declaration 0x2a81760
    TourismIntoFavor();
    // XP2 declaration 0x2a81c40
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
