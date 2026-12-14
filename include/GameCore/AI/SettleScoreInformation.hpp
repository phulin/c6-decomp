#pragma once

#include "xp2/types.hpp"
#include "Types/Vector.hpp"
#include "c6/fixed_point.hpp"
#include <string>

namespace GameCore::AI {

// Implicit special members.
// Linux XP2 RVA 0x2128200 0x21282c0 0x2132510 0x2132610
class SettleScoreInformation {
public:
    int PlotIndex;  // 0x0
    c6::FixedPointT<8> Score;  // 0x4
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>> IsGoodReason;  // 0x8
    ::Types::Vector<std::string, ::Types::LinearAlloc::Default<1, 0>> Title;  // 0x20
    ::Types::Vector<std::string, ::Types::LinearAlloc::Default<1, 0>> Explanation;  // 0x38
};

} // namespace GameCore::AI
