#pragma once

#include "GameCore/AI/BehaviorTree/Blackboard.hpp"
#include "GameCore/AI/BehaviorTree/BlackboardVector.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.inl"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 template Blackboard.GetList
template<class T>
BlackboardVector<T>* Blackboard::GetList(DataTypes type) {
    return static_cast<BlackboardVector<T>*>(m_indexer[static_cast<int>(type)]);
}

// Linux XP2 template Blackboard.GetListConst
template<class T>
const BlackboardVector<T>* Blackboard::GetList(DataTypes type) const {
    return static_cast<const BlackboardVector<T>*>(m_indexer[static_cast<int>(type)]);
}

// Linux XP2 template Blackboard.Get
template<class T, DataTypes Type>
uint Blackboard::Get(const String::Basic& tag, const T* defaultValue) {
    const auto hash = tag.Hash();
    auto* list = static_cast<BlackboardVector<T>*>(m_indexer[static_cast<int>(Type)]);
    uint index;
    if (tag.GetLength() > 0 && m_dataStringTable.GetIndex(hash, Type, index)) {
        if (defaultValue) {
            T* val = &(*list)[index];
            *val = *defaultValue;
        }
        return index;
    }
    uint newIndex;
    if (defaultValue) newIndex = list->emplace(*defaultValue);
    else newIndex = list->emplace(T{});
    if (tag.GetLength() > 0) m_dataStringTable.SetIndex(hash, Type, newIndex);
    return newIndex;
}

} // namespace GameCore::AI::BehaviorTree
