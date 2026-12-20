#pragma once

#include "GameCore/AI/BehaviorTree/DataEntry.hpp"

#include <vector>

namespace GameCore::AI::BehaviorTree {

class StringTable {
public:
    // Linux XP2 RVA 0x26c42b0
    StringTable() = default;

    // Linux XP2 RVA 0x26c4e50
    ~StringTable() = default;

    // Linux XP2 RVA 0x26e75f0
    StringTable& operator=(const StringTable&) = default;

    bool GetIndex(unsigned stringHash, DataTypes type, unsigned& index);
    void SetIndex(unsigned stringHash, DataTypes type, unsigned index);
    void Clear();
    void Write(Serialization::OStream& stream) const;
    void Read(Serialization::IStream& stream);
private:
    std::vector<DataEntry> m_indexTable;
};

} // namespace GameCore::AI::BehaviorTree
