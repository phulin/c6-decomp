#pragma once

#include "XP2/Types.hpp"
#include "Serialization/MessageStream.hpp"

#include <algorithm>
#include <span>
#include <vector>

namespace GameCore::AI::BehaviorTree {

enum class BEHAVIOR_TREE_PRIORITY : int {
    BTP_NO_PRIORITY, BTP_LOW_PRIORITY, BTP_MEDIUM_PRIORITY, BTP_HIGH_PRIORITY
};

template<class T>
class BehaviorTreePriority {
public:
    // Linux XP2 template BehaviorTreePriority.default
    BehaviorTreePriority() : Item(static_cast<T>(-1)), NumTurns(-1), Priority{} {}

    // Linux XP2 template BehaviorTreePriority.value
    BehaviorTreePriority(T item, int turns, BEHAVIOR_TREE_PRIORITY priority)
        : Item(item), NumTurns(turns), Priority(priority) {}

    // Linux XP2 template BehaviorTreePriority.less
    bool operator<(const BehaviorTreePriority& other) const {
        return Priority == other.Priority ? NumTurns < other.NumTurns : Priority > other.Priority;
    }

    T Item;
    int NumTurns;
    BEHAVIOR_TREE_PRIORITY Priority;
};

template<class T>
using PriorityList = std::vector<BehaviorTreePriority<T>>;

using DefinitionHashes = std::span<const unsigned>;

namespace board_stream {
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;

inline int index(DefinitionHashes hashes, unsigned hash) {
    if (hash < hashes.size()) return static_cast<int>(hash);
    if (hash == UINT32_MAX) return -1;
    auto pos = std::ranges::find(hashes, hash);
    return pos == hashes.end() ? -1 : static_cast<int>(pos - hashes.begin());
}

// Linux XP2 template BehaviorTreePriority.write
template<class T>
void Write(std::ostream& out, const BehaviorTreePriority<T>& item, DefinitionHashes hashes) {
    unsigned key = static_cast<unsigned>(item.Item);
    if constexpr (!std::is_same_v<T, unsigned>) {
        if (key < hashes.size()) key = hashes[key];
        else if (index(hashes, key) == -1) key = UINT32_MAX;
    }
    Write(out, key);
    Write(out, item.NumTurns);
    Write(out, item.Priority);
}

// Linux XP2 template BehaviorTreePriority.read
template<class T>
void Read(std::istream& in, BehaviorTreePriority<T>& item, DefinitionHashes hashes) {
    unsigned key;
    Read(in, key);
    if constexpr (std::is_same_v<T, unsigned>) item.Item = key;
    else item.Item = static_cast<T>(index(hashes, key));
    Read(in, item.NumTurns);
    Read(in, item.Priority);
}
} // namespace board_stream
} // namespace GameCore::AI::BehaviorTree
