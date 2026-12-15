#pragma once

#include "XP2/Types.hpp"

namespace Simulation {
struct ArchiveSync;
ArchiveSync* BehaviorTreeArchiveSync();
}

namespace GameCore::AI::BehaviorTree {

void InitializeBehaviorTreeNodeIndices();
} // namespace GameCore::AI::BehaviorTree
