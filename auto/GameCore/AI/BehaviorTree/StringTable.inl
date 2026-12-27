#pragma once
#include "GameCore/AI/BehaviorTree/StringTable.hpp"
#include "GameCore/AI/BehaviorTree/DataEntry.hpp"
#include "Serialization/Sequence.inl"
#include "Types/Vector.inl"
namespace GameCore::AI::BehaviorTree {
inline StringTable::StringTable() = default;
}
namespace GameCore::AI::BehaviorTree {
inline void StringTable::Clear() { m_indexTable.clear(); }
}
namespace GameCore::AI::BehaviorTree {
inline void StringTable::Read(::Serialization::IStream& stream) {
    uint version;
    stream >> version;
    stream >> m_indexTable;
}
}
