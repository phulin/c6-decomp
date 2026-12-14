#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

class DataEntry {
public:
    // XP2 declaration 0x26c3700
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26c3790
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26c4b00
    DataEntry(unsigned int stringHash);
    // XP2 declaration 0x26c6bd0
    DataEntry();
private:
    xp2::Type<"const int"> UNINITIALIZED_INDEX;
    unsigned int LabelHash;  // 0x0
    xp2::Type<"int[12]"> Indices;  // 0x4
};

} // namespace xp2::GameCore::AI::BehaviorTree
