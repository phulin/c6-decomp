#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 template SharedData.Zero
template<class T>
SharedData<T> SharedData<T>::Zero() {
    SharedData result;
    result.m_storage = nullptr;
    result.m_dataType = -1;
    result.m_index = UINT32_MAX;
    return result;
}

// Linux XP2 template SharedData.Initialize
template<class T>
void SharedData<T>::Initialize(BlackboardVector<T>* vec, int dataType, uint index) {
    m_storage = vec;
    m_dataType = dataType;
    m_index = index;
}

// Linux XP2 template SharedData.DataTypeConst
template<class T>
int SharedData<T>::DataType() const { return m_dataType; }

// Linux XP2 template SharedData.IndexConst
template<class T>
uint SharedData<T>::Index() const { return m_index; }

// Linux XP2 template SharedData.Get
template<class T>
T* SharedData<T>::Get() {
    if (!m_storage || m_index == UINT32_MAX || m_index >= m_storage->size()) return nullptr;
    return &m_storage->at(static_cast<int>(m_index));
}

// Linux XP2 template SharedData.GetConst
template<class T>
const T* SharedData<T>::Get() const {
    if (!m_storage || m_index == UINT32_MAX || m_index >= m_storage->size()) return nullptr;
    return &m_storage->at(static_cast<int>(m_index));
}

// Linux XP2 template SharedData.Reinit
template<class T>
void SharedData<T>::Reinit(Blackboard& board) {
    m_storage = m_dataType == -1 ? nullptr : board.GetList<T>(static_cast<DataTypes>(m_dataType));
}

// Linux XP2 template SharedData.Release
template<class T>
void SharedData<T>::Release() {
    if (m_storage) m_storage->free(m_index);
}

// Linux XP2 template SharedData.WriteConst
template<class T>
void SharedData<T>::Write(Serialization::OStream& stream) const {
    stream << m_dataType;
    stream << (Get() ? m_index : UINT32_MAX);
}

// Linux XP2 template SharedData.Read
template<class T>
void SharedData<T>::Read(Serialization::IStream& stream) {
    stream >> m_dataType;
    stream >> m_index;
}

} // namespace GameCore::AI::BehaviorTree
