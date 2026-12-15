#pragma once

#include "GameCore/AI/BehaviorTree/Blackboard.hpp"

namespace GameCore::AI::BehaviorTree {

template<class T>
class SharedData {
    using Storage = BlackboardVector<StoredValue<T>>;
    struct Fields {
        Storage* m_storage = nullptr;
        int m_dataType = -1;
        unsigned m_index = UINT32_MAX;
    };

    // The factory binds mutable handles even for const inputs and unsigned
    // views of INT_DATA. Give those views a real handle subobject at offset 0.
    template<class> friend class SharedData;
    friend class NodeDefinition;
    static constexpr bool isView = !std::is_same_v<T, StoredValue<T>>;
    std::conditional_t<isView, SharedData<StoredValue<T>>, Fields> data;

    SharedData<StoredValue<T>>& handle() {
        if constexpr (isView) return data;
        else return *this;
    }
    const auto& fields() const {
        if constexpr (isView) return data.fields();
        else return data;
    }

public:
    // Linux XP2 template SharedData.Zero
    static SharedData Zero() { return {}; }

    // Linux XP2 template SharedData.Initialize
    void Initialize(Storage* vec, int dataType, unsigned index) {
        handle().data = {vec, dataType, index};
    }

    // Linux XP2 template SharedData.DataTypeConst
    int DataType() const { return fields().m_dataType; }

    // Linux XP2 template SharedData.IndexConst
    unsigned Index() const { return fields().m_index; }

private:
    T* lookup() const {
        const auto& [m_storage, m_dataType, m_index] = fields();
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
        auto& slot = handle().data;
        slot.m_storage = slot.m_index == UINT32_MAX || slot.m_dataType == -1
            ? nullptr : board.GetList<T>(static_cast<DataTypes>(slot.m_dataType));
    }

    // Linux XP2 template SharedData.Release
    void Release() {
        if (auto* storage = fields().m_storage) storage->free(Index());
    }

    // Linux XP2 template SharedData.WriteConst
    void Write(std::ostream& out) const {
        board_stream::Write(out, DataType());
        board_stream::Write(out, Get() ? Index() : UINT32_MAX);
    }

    // Linux XP2 template SharedData.Read
    void Read(std::istream& in) {
        board_stream::Read(in, handle().data.m_dataType);
        board_stream::Read(in, handle().data.m_index);
    }
};
} // namespace GameCore::AI::BehaviorTree
