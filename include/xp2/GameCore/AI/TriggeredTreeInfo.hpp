#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class TriggeredTreeInfo {
public:
    // XP2 declaration 0x21036b0
    TriggeredTreeInfo();
    // XP2 declaration 0x2103710
    ~TriggeredTreeInfo();
    // XP2 declaration 0x2112060
    GameCore::AI::TriggeredTreeInfo & operator=(const GameCore::AI::TriggeredTreeInfo &);
    // XP2 declaration 0x26e8bd0
    TriggeredTreeInfo(const GameCore::AI::TriggeredTreeInfo &);
    // XP2 declaration 0x26e8c90
    TriggeredTreeInfo(GameCore::AI::TriggeredTreeInfo &&);
private:
    String::Basic TreeName;  // 0x0
    String::Basic OpName;  // 0x8
    int Priority;  // 0x10
};

} // namespace xp2::GameCore::AI
