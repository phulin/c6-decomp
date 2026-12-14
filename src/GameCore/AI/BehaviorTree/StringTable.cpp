#include "GameCore/AI/BehaviorTree/StringTable.hpp"
#include "Serialization/MessageStream.hpp"

#include <algorithm>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26c42c0
bool StringTable::GetIndex(unsigned stringHash, DataTypes type, unsigned& index) {
    auto entry = std::ranges::find(m_indexTable, stringHash, &DataEntry::LabelHash);
    if (entry == m_indexTable.end()) {
        m_indexTable.emplace_back(stringHash);
        return false;
    }
    const int stored = entry->Indices[static_cast<int>(type)];
    if (stored == DataEntry::UNINITIALIZED_INDEX) return false;
    index = stored;
    return true;
}

// Linux XP2 RVA 0x26c43b0
void StringTable::SetIndex(unsigned stringHash, DataTypes type, unsigned index) {
    auto entry = std::ranges::find(m_indexTable, stringHash, &DataEntry::LabelHash);
    if (entry == m_indexTable.end()) return;
    auto& stored = entry->Indices[static_cast<int>(type)];
    if (stored == DataEntry::UNINITIALIZED_INDEX) stored = static_cast<int>(index);
}

// Linux XP2 RVA 0x26c43a0
void StringTable::Clear() { m_indexTable.clear(); }

// Linux XP2 RVA 0x26c3840
void StringTable::Write(std::ostream& out) const {
    Simulation::MessageStream::Write(out, 1u);
    Simulation::MessageStream::Write(out, static_cast<unsigned>(m_indexTable.size()));
    for (const auto& entry : m_indexTable) entry.Write(out);
}

// Linux XP2 RVA 0x26c38a0
void StringTable::Read(std::istream& in) {
    unsigned version, count;
    Simulation::MessageStream::Read(in, version);
    Simulation::MessageStream::Read(in, count);
    m_indexTable.clear();
    for (unsigned i = 0; i < count; ++i) m_indexTable.emplace_back().Read(in);
}

} // namespace GameCore::AI::BehaviorTree
