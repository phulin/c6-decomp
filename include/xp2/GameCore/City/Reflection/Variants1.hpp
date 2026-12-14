#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x2718060
    Variants1();
    // XP2 declaration 0x2718760
    ~Variants1();
    // XP2 declaration 0x271b400
    GameCore::City::Reflection::Variants1 & operator=(const GameCore::City::Reflection::Variants1 &);
private:
    GameCore::PlayerTypes m_eOwner;  // 0x0
    GameCore::PlayerTypes m_eOwnerBeforeOccupation;  // 0x4
    int m_iPopulation;  // 0x8
    String::Basic m_szName;  // 0x10
    bool m_bCapital;  // 0x18
    bool m_bDelayedDeath;  // 0x19
    bool m_bTransferring;  // 0x1a
    bool m_bOccupied;  // 0x1b
};

} // namespace xp2::GameCore::City::Reflection
