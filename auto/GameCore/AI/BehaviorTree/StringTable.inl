#pragma once
#include "GameCore/AI/BehaviorTree/StringTable.hpp"
namespace GameCore::AI::BehaviorTree {
inline StringTable::StringTable() = default;
}
namespace GameCore::AI::BehaviorTree {
inline void StringTable::Clear() { m_indexTable.clear(); }
}
