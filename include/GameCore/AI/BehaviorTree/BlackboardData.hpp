#pragma once

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "FixedPointT.hpp"
#include "Serialization/StringStream.hpp"
#include "String/Basic.hpp"

namespace GameCore::AI::BehaviorTree {

template<class T>
class BlackboardData {
public:
    static constexpr int AVAILABLE_INDEX = -1;

    static T defaultValue() {
        if constexpr (std::is_same_v<T, Simulation::PlotCoord>) return Simulation::PlotCoord::Default();
        else return T{};
    }

    // Linux XP2 template BlackboardData.default
    BlackboardData() : m_data(defaultValue()), m_nextUnusedIndex(AVAILABLE_INDEX) {}

    // Linux XP2 template BlackboardData.copy
    BlackboardData(const BlackboardData&) = default;
    BlackboardData& operator=(const BlackboardData&) = default;

    // Linux XP2 template BlackboardData.~BlackboardData
    ~BlackboardData() { m_nextUnusedIndex = AVAILABLE_INDEX; }

    // Linux XP2 template BlackboardData.Data
    T& Data() { return m_data; }

    // Linux XP2 template BlackboardData.DataConst
    const T& Data() const { return m_data; }

    // Linux XP2 template BlackboardData.NextUnusedConst
    int NextUnused() const { return m_nextUnusedIndex; }

    // Linux XP2 template BlackboardData.Reset
    void Reset() { m_nextUnusedIndex = AVAILABLE_INDEX; }

    // Linux XP2 template BlackboardData.Uninitialize
    void Uninitialize(int nextUnused) { m_nextUnusedIndex = nextUnused; }

    // Linux XP2 template BlackboardData.Serialize
    static void Serialize(std::ostream& out, const BlackboardData& slot, DefinitionHashes hashes = {}) {
        using board_stream::Write;
        Write(out, 1);
        if constexpr (std::is_same_v<T, String::Basic>) {
            Simulation::MessageStream::WriteString(out, {slot.m_data.c_str(), slot.m_data.GetLength()});
        } else if constexpr (std::is_same_v<T, FixedPointT<8>>) {
            Write(out, slot.m_data.raw);
        } else if constexpr (requires { slot.m_data.size(); }) {
            Write(out, static_cast<unsigned>(slot.m_data.size()));
            for (const auto& item : slot.m_data) Write(out, item, hashes);
        } else {
            Write(out, slot.m_data);
        }
        Write(out, slot.m_nextUnusedIndex);
    }

    // Linux XP2 template BlackboardData.Deserialize
    static void Deserialize(std::istream& in, BlackboardData& slot, DefinitionHashes hashes = {}) {
        using board_stream::Read;
        int version;
        Read(in, version);
        if constexpr (std::is_same_v<T, String::Basic>) {
            std::string value;
            Simulation::MessageStream::ReadString(in, value);
            slot.m_data.Assign(value.c_str(), value.size());
        } else if constexpr (std::is_same_v<T, FixedPointT<8>>) {
            Read(in, slot.m_data.raw);
        } else if constexpr (requires { slot.m_data.size(); }) {
            unsigned count;
            Read(in, count);
            slot.m_data.clear();
            for (unsigned i = 0; i < count; ++i) Read(in, slot.m_data.emplace_back(), hashes);
        } else {
            Read(in, slot.m_data);
        }
        Read(in, slot.m_nextUnusedIndex);
    }

private:
    T m_data;
    int m_nextUnusedIndex;
};

} // namespace GameCore::AI::BehaviorTree
