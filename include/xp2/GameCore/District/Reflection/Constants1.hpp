#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::District::Reflection {

class Constants1 {
public:
    // XP2 declaration 0x2726770
    Constants1();
    // XP2 declaration 0x2726b60
    Constants1(GameCore::District::Reflection::Constants1 &&);
    // XP2 declaration 0x27274f0
    Constants1(const GameCore::District::Reflection::Constants1 &);
private:
    unsigned int m_id;  // 0x0
    GameCore::PlotCoord m_kLocation;  // 0x4
    GameCore::DistrictTypes m_eDistrictType;  // 0xc
    bool m_bIsCityCenter;  // 0x10
};

} // namespace xp2::GameCore::District::Reflection
