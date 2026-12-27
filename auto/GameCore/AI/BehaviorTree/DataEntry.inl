#pragma once
#include "GameCore/AI/BehaviorTree/DataEntry.hpp"
namespace GameCore::AI::BehaviorTree {
inline DataEntry::DataEntry(uint hash) : LabelHash(hash) {
    for (int& index : Indices) index = UNINITIALIZED_INDEX;
}
}
namespace GameCore::AI::BehaviorTree {
inline DataEntry::DataEntry()
    : LabelHash(UINT32_MAX),
      Indices{UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX,
              UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX,
              UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX} {}
}
