#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::BehaviorTree {

enum NODE_SHAPE { NS_PARENT = 0, NS_LEAF = 1, NS_DECISION = 2, NS_DECORATOR = 3, NS_SUBTREE = 4, };

} // namespace GameCore::AI::BehaviorTree
