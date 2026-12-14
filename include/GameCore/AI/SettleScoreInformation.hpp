#pragma once

#include "xp2/types.hpp"
#include <EASTL/vector.h>
#include <string>
#include <vector>

namespace GameCore::AI {

class SettleScoreInformation {
public:
    // XP2 declaration 0x2128200
    SettleScoreInformation();
    // XP2 declaration 0x21282c0
    ~SettleScoreInformation();
    // XP2 declaration 0x2132510
    SettleScoreInformation(const GameCore::AI::SettleScoreInformation &);
    // XP2 declaration 0x2132610
    SettleScoreInformation(GameCore::AI::SettleScoreInformation &&);
private:
    int PlotIndex;  // 0x0
    GameCore::FixedPoint Score;  // 0x4
    eastl::vector<bool> IsGoodReason;  // 0x8
    std::vector<std::string> Title;  // 0x20
    std::vector<std::string> Explanation;  // 0x38
};

} // namespace GameCore::AI
