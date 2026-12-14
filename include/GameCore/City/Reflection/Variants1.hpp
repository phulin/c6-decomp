#pragma once

#include "XP2/Types.hpp"
#include <string>

namespace GameCore::City::Reflection {

// Implicit special members.
// Linux XP2 RVA 0x2718060 0x2718760 0x271b400
class Variants1 {
public:
    GameCore::PlayerTypes m_eOwner;  // 0x0
    GameCore::PlayerTypes m_eOwnerBeforeOccupation;  // 0x4
    int m_iPopulation;  // 0x8
    std::string m_szName;  // 0x10
    bool m_bCapital;  // 0x18
    bool m_bDelayedDeath;  // 0x19
    bool m_bTransferring;  // 0x1a
    bool m_bOccupied;  // 0x1b
};

} // namespace GameCore::City::Reflection
