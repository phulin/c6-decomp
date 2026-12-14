#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class BoostSupport {
public:
    // XP2 declaration 0x1fce3d0
    BoostSupport(const GameCore::AI::BoostSupport &);
    // XP2 declaration 0x1fce4a0
    BoostSupport(GameCore::AI::BoostSupport &&);
    // XP2 declaration 0x1fce580
    ~BoostSupport();
    // XP2 declaration 0x21037b0
    BoostSupport();
    // XP2 declaration 0x21135b0
    GameCore::AI::BoostSupport & operator=(const GameCore::AI::BoostSupport &);
private:
    String::Basic BehaviorTreeName;  // 0x0
    uint32_t OperationNameHash;  // 0x8
    uint32_t UniquenessHash;  // 0xc
    uint32_t TestFunctionHash;  // 0x10
    GameCore::AI::BoostFunction BoostTestFunction;  // 0x20
};

} // namespace xp2::GameCore::AI
