#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "String/Basic.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree {

struct DataEntry {
    static const int UNINITIALIZED_INDEX = -1;
    uint LabelHash;
    int Indices[12];
    // XP2 declaration 0x26c6bd0
    DataEntry();
    DataEntry(const ::String::Basic &);
    // XP2 declaration 0x26c4b00
    DataEntry(uint stringHash);
    // XP2 declaration 0x26c3790
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x26c3700
    void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI::BehaviorTree
