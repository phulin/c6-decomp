#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City::Reflection {

class Constants1 {
public:
    // XP2 declaration 0x2718050
    Constants1();
private:
    unsigned int m_id;  // 0x0
    GameCore::PlotCoord m_kLocation;  // 0x4
    GameCore::PlayerTypes m_eOriginalOwner;  // 0xc
    bool m_bOriginalCapital;  // 0x10
};

} // namespace xp2::GameCore::City::Reflection
