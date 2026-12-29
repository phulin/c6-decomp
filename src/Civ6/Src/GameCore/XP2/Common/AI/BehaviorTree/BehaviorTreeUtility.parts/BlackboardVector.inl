#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardData.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 template BlackboardVector.BlackboardVector
template<class T>
BlackboardVector<T>::BlackboardVector() : m_firstUnusedIndex(FREE_BUT_NO_FOLLOWUP_INDEX) {}

// Generated class uses implicit destruction and copy assignment.
// Linux XP2 template BlackboardVector.~BlackboardVector
// Linux XP2 template BlackboardVector.operator=

// Linux XP2 template BlackboardVector.reserve
template<class T>
void BlackboardVector<T>::reserve(size_t num) { m_data.reserve(num); }

// Linux XP2 template BlackboardVector.clear
template<class T>
void BlackboardVector<T>::clear() {
    m_data.clear();
    m_firstUnusedIndex = FREE_BUT_NO_FOLLOWUP_INDEX;
}

// Linux XP2 template BlackboardVector.sizeConst
template<class T>
size_t BlackboardVector<T>::size() const { return m_data.size(); }

// Linux XP2 template BlackboardVector.at
template<class T>
T& BlackboardVector<T>::at(int index) { return m_data[index].Data(); }

// Linux XP2 template BlackboardVector.operator[]
template<class T>
T& BlackboardVector<T>::operator[](int index) { return m_data[index].Data(); }

// Linux XP2 template BlackboardVector.operator[]Const
template<class T>
const T& BlackboardVector<T>::operator[](int index) const { return m_data[index].Data(); }

// Linux XP2 template BlackboardVector.free
template<class T>
void BlackboardVector<T>::free(uint num) {
    if (num >= m_data.size() || m_data[num].NextUnused() != AVAILABLE_INDEX) return;
    m_data[num].Uninitialize(m_firstUnusedIndex);
    m_firstUnusedIndex = static_cast<int>(num);
}

// Linux XP2 template BlackboardVector.emplace
template<class T>
T& BlackboardVector<T>::emplace() {
    if (m_firstUnusedIndex < 0) return m_data.emplace_back().Data();
    auto& slot = m_data[m_firstUnusedIndex];
    m_firstUnusedIndex = slot.NextUnused();
    slot.Reset();
    return slot.Data();
}

// Linux XP2 template BlackboardVector.insert
template<class T>
int BlackboardVector<T>::emplace(const T& val) {
    const int index = m_firstUnusedIndex;
    if (index < 0) {
        m_data.emplace_back().Data() = val;
        return static_cast<int>(m_data.size() - 1);
    }
    auto& slot = m_data[index];
    m_firstUnusedIndex = slot.NextUnused();
    slot.Reset();
    slot.Data() = val;
    return index;
}

// Linux XP2 template BlackboardVector.Serialize
template<class T>
void BlackboardVector<T>::Serialize(Serialization::OStream& out, const BlackboardVector& list) {
    const int version = 1;
    out << version;
    out << list.m_data;
    out << list.m_firstUnusedIndex;
}

// Linux XP2 template BlackboardVector.Deserialize
template<class T>
void BlackboardVector<T>::Deserialize(Serialization::IStream& in, BlackboardVector& list) {
    int version;
    in >> version;
    in >> list.m_data;
    in >> list.m_firstUnusedIndex;
}

} // namespace GameCore::AI::BehaviorTree
