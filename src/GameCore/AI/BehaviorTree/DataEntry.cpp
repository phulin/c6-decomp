#include "GameCore/AI/BehaviorTree/DataEntry.hpp"
#include "GameCore/AI/BehaviorTree/DataTypes.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26c4b00
DataEntry::DataEntry(uint hash) : LabelHash(hash) {
    for (int& index : Indices) index = UNINITIALIZED_INDEX;
}

// Linux XP2 RVA 0x26c6bd0
DataEntry::DataEntry()
    : LabelHash(UINT32_MAX),
      Indices{UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX,
              UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX,
              UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX} {}

// Linux XP2 RVA 0x26c3700
void DataEntry::Write(::Serialization::OStream& stream) const {
    const uint version = 1;
    stream << version;
    stream << LabelHash;
    stream << DataTypes::NUM_TREE_DATA_TYPES;
    for (int i = 0; i < static_cast<int>(DataTypes::NUM_TREE_DATA_TYPES); ++i)
        stream << Indices[i];
}

// Linux XP2 RVA 0x26c3790
void DataEntry::Read(::Serialization::IStream& stream) {
    uint version;
    int numTypes;
    stream >> version;
    stream >> LabelHash;
    stream >> numTypes;
    for (int i = 0; i < numTypes; ++i) {
        if (i <= 11) {
            stream >> Indices[i];
        } else {
            int dummy;
            stream >> dummy;
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
