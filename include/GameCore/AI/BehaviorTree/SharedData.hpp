#pragma once

#include "GameCore/AI/BehaviorTree/Blackboard.hpp"

namespace GameCore::AI::BehaviorTree {

template<class T>
class SharedData {
    using Storage = BlackboardVector<StoredValue<T>>;
public:
    // Linux XP2 template SharedData.Zero
    static SharedData Zero() { return {}; }

    // Linux XP2 template SharedData.Initialize
    void Initialize(Storage* vec, int dataType, unsigned index) {
        m_storage = vec;
        m_dataType = dataType;
        m_index = index;
    }

    // Linux XP2 template SharedData.DataTypeConst
    int DataType() const { return m_dataType; }

    // Linux XP2 template SharedData.IndexConst
    unsigned Index() const { return m_index; }

private:
    T* lookup() const {
        if (!m_storage || m_index == UINT32_MAX || m_index >= m_storage->size()) return nullptr;
        auto& value = m_storage->at(static_cast<int>(m_index));
        if constexpr (std::is_same_v<std::remove_const_t<T>, unsigned>)
            return reinterpret_cast<unsigned*>(&value);
        else return &value;
    }

public:
    // Linux XP2 template SharedData.Get
    T* Get() { return lookup(); }

    // Linux XP2 template SharedData.GetConst
    const T* Get() const { return lookup(); }

    // Linux XP2 template SharedData.Reinit
    void Reinit(Blackboard& board) {
        m_storage = m_dataType == -1 ? nullptr : board.GetList<T>(static_cast<DataTypes>(m_dataType));
    }

    // Linux XP2 template SharedData.Release
    void Release() {
        if (m_storage) m_storage->free(m_index);
    }

    // Linux XP2 template SharedData.WriteConst
    void Write(std::ostream& out) const {
        board_stream::Write(out, m_dataType);
        board_stream::Write(out, Get() ? m_index : UINT32_MAX);
    }

    // Linux XP2 template SharedData.Read
    void Read(std::istream& in) {
        board_stream::Read(in, m_dataType);
        board_stream::Read(in, m_index);
    }

private:
    Storage* m_storage = nullptr;
    int m_dataType = -1;
    unsigned m_index = UINT32_MAX;
};
} // namespace GameCore::AI::BehaviorTree
