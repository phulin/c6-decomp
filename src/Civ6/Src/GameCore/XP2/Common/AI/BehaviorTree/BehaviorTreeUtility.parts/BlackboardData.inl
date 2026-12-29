#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Reconstruction/src/GameCore/AI/BehaviorTree/Streams.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 template BlackboardData.default
template<class T>
BlackboardData<T>::BlackboardData() : m_data(), m_nextUnusedIndex(AVAILABLE_INDEX) {}

// Linux XP2 template BlackboardData.copy
// Implicit memberwise copy constructor on the generated class.

// Linux XP2 template BlackboardData.~BlackboardData
template<class T>
BlackboardData<T>::~BlackboardData() { m_nextUnusedIndex = AVAILABLE_INDEX; }

// Linux XP2 template BlackboardData.Data
template<class T>
T& BlackboardData<T>::Data() { return m_data; }

// Linux XP2 template BlackboardData.DataConst
template<class T>
const T& BlackboardData<T>::Data() const { return m_data; }

// Linux XP2 template BlackboardData.NextUnusedConst
template<class T>
int BlackboardData<T>::NextUnused() const { return m_nextUnusedIndex; }

// Linux XP2 template BlackboardData.Reset
template<class T>
void BlackboardData<T>::Reset() { m_nextUnusedIndex = AVAILABLE_INDEX; }

// Linux XP2 template BlackboardData.Uninitialize
template<class T>
void BlackboardData<T>::Uninitialize(int nextUnused) { m_nextUnusedIndex = nextUnused; }

// Linux XP2 template BlackboardData.Serialize
template<class T>
void BlackboardData<T>::Serialize(Serialization::OStream& out, const BlackboardData& slot) {
    const int version = 1;
    out << version;
    out << slot.m_data;
    out << slot.m_nextUnusedIndex;
}

// Linux XP2 template BlackboardData.Deserialize
template<class T>
void BlackboardData<T>::Deserialize(Serialization::IStream& in, BlackboardData& slot) {
    int version;
    in >> version;
    in >> slot.m_data;
    in >> slot.m_nextUnusedIndex;
}

} // namespace GameCore::AI::BehaviorTree
