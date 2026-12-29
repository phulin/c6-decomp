#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/Sequence.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/AI/BehaviorTree/StringTable.cpp.h"

#include <EASTL/algorithm.h>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26c42c0
bool StringTable::GetIndex(uint hash, DataTypes type, uint& index) {
    auto* entry = eastl::find_if(m_indexTable.begin(), m_indexTable.end(),
                                 [&hash](const DataEntry& row) { return row.LabelHash == hash; });
    if (entry == m_indexTable.end()) {
        m_indexTable.push_back(DataEntry(hash));
        return false;
    }
    const int stored = entry->Indices[static_cast<int>(type)];
    if (stored == DataEntry::UNINITIALIZED_INDEX) return false;
    index = stored;
    return true;
}

// Linux XP2 RVA 0x26c43b0
void StringTable::SetIndex(uint hash, DataTypes type, uint index) {
    auto* entry = eastl::find_if(m_indexTable.begin(), m_indexTable.end(),
                                 [&hash](const DataEntry& row) { return row.LabelHash == hash; });
    if (entry == m_indexTable.end()) return;
    auto& stored = entry->Indices[static_cast<int>(type)];
    if (stored == DataEntry::UNINITIALIZED_INDEX) stored = static_cast<int>(index);
}

// Linux XP2 RVA 0x26c3840
void StringTable::Write(::Serialization::OStream& stream) const {
    uint version = 1;
    stream << version;
    stream << m_indexTable;
}

} // namespace GameCore::AI::BehaviorTree
