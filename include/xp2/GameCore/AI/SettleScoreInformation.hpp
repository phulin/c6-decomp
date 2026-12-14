#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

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
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> IsGoodReason;  // 0x8
    xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> Title;  // 0x20
    xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> Explanation;  // 0x38
};

} // namespace xp2::GameCore::AI
