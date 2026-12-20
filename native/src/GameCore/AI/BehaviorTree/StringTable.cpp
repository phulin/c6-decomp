#include "GameCore/AI/BehaviorTree/StringTable.hpp"
#include "GameCore/AI/BehaviorTree/DataEntry.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26c43a0
void StringTable::Clear() { m_indexTable.clear(); }

} // namespace GameCore::AI::BehaviorTree
