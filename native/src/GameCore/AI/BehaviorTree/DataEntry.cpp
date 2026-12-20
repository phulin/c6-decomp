#include "GameCore/AI/BehaviorTree/DataEntry.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26c6bd0
DataEntry::DataEntry()
    : DataEntry(UINT32_MAX) {}

} // namespace GameCore::AI::BehaviorTree
