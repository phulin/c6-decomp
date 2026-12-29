#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/Sequence.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
namespace GameCore::AI::BehaviorTree {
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
