#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::BehaviorTree {

struct DecisionState {
    unsigned int Parent;
    unsigned int Jump;
    unsigned int FirstChild;
    unsigned int LastChild;
    unsigned int StartAt;
};

} // namespace GameCore::AI::BehaviorTree
