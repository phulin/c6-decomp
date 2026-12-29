#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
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
