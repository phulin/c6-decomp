#include "GameCore/AI/BehaviorTree/DataEntry.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26c4b00
DataEntry::DataEntry(uint hash) : LabelHash(hash) {
    for (int& index : Indices) index = UNINITIALIZED_INDEX;
}

// Linux XP2 RVA 0x26c6bd0
DataEntry::DataEntry()
    : DataEntry(UINT32_MAX) {}

} // namespace GameCore::AI::BehaviorTree
