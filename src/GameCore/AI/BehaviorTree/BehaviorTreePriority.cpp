#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"

namespace GameCore::AI::BehaviorTree::board_stream {

int index(DefinitionHashes hashes, unsigned hash) {
    if (hash < hashes.size()) return static_cast<int>(hash);
    if (hash == UINT32_MAX) return -1;
    auto pos = std::ranges::find(hashes, hash);
    return pos == hashes.end() ? -1 : static_cast<int>(pos - hashes.begin());
}

} // namespace GameCore::AI::BehaviorTree::board_stream
