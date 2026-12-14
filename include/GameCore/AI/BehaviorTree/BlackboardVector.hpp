#pragma once

#include "GameCore/AI/BehaviorTree/BlackboardData.hpp"

namespace GameCore::AI::BehaviorTree {

template<class T>
class BlackboardVector {
    using Slot = BlackboardData<T>;
    static constexpr int End = -2;
public:
    // Linux XP2 template BlackboardVector.BlackboardVector
    BlackboardVector() : m_firstUnusedIndex(End) {}

    // Linux XP2 template BlackboardVector.~BlackboardVector
    ~BlackboardVector() = default;

    // Linux XP2 template BlackboardVector.operator=
    BlackboardVector& operator=(const BlackboardVector&) = default;

    // Linux XP2 template BlackboardVector.reserve
    void reserve(std::size_t num) { m_data.reserve(num); }

    // Linux XP2 template BlackboardVector.clear
    void clear() {
        m_data.clear();
        m_firstUnusedIndex = End;
    }

    // Linux XP2 template BlackboardVector.sizeConst
    std::size_t size() const { return static_cast<unsigned>(m_data.size()); }

    // Linux XP2 template BlackboardVector.at
    T& at(int index) { return m_data[index].Data(); }

    // Linux XP2 template BlackboardVector.operator[]
    T& operator[](int index) { return m_data[index].Data(); }

    // Linux XP2 template BlackboardVector.operator[]Const
    const T& operator[](int index) const { return m_data[index].Data(); }

    // Linux XP2 template BlackboardVector.free
    void free(unsigned num) {
        if (num >= size() || m_data[num].NextUnused() != Slot::AVAILABLE_INDEX) return;
        m_data[num].Uninitialize(m_firstUnusedIndex);
        m_firstUnusedIndex = static_cast<int>(num);
    }

    // Linux XP2 template BlackboardVector.emplace
    T& emplace() {
        if (m_firstUnusedIndex < 0) return m_data.emplace_back().Data();
        auto& slot = m_data[m_firstUnusedIndex];
        m_firstUnusedIndex = slot.NextUnused();
        slot.Reset();
        return slot.Data();
    }

    // Linux XP2 template BlackboardVector.insert
    int emplace(const T& value) {
        const int reused = m_firstUnusedIndex;
        emplace() = value;
        return reused < 0 ? static_cast<int>(size() - 1) : reused;
    }

    // Linux XP2 template BlackboardVector.Serialize
    static void Serialize(std::ostream& out, const BlackboardVector& list, DefinitionHashes hashes = {}) {
        board_stream::Write(out, 1);
        board_stream::Write(out, static_cast<unsigned>(list.size()));
        for (const auto& slot : list.m_data) Slot::Serialize(out, slot, hashes);
        board_stream::Write(out, list.m_firstUnusedIndex);
    }

    // Linux XP2 template BlackboardVector.Deserialize
    static void Deserialize(std::istream& in, BlackboardVector& list, DefinitionHashes hashes = {}) {
        int version;
        unsigned count;
        board_stream::Read(in, version);
        board_stream::Read(in, count);
        list.m_data.clear();
        for (unsigned i = 0; i < count; ++i)
            Slot::Deserialize(in, list.m_data.emplace_back(), hashes);
        board_stream::Read(in, list.m_firstUnusedIndex);
    }

private:
    std::vector<Slot> m_data;
    int m_firstUnusedIndex;
};
} // namespace GameCore::AI::BehaviorTree
