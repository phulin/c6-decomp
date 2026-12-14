#include "GameCore/AI/BehaviorTree/DataEntry.hpp"
#include "Serialization/MessageStream.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26c4b00
DataEntry::DataEntry(unsigned stringHash) : LabelHash(stringHash) {
    Indices.fill(UNINITIALIZED_INDEX);
}

// Linux XP2 RVA 0x26c6bd0
DataEntry::DataEntry() : DataEntry(UINT32_MAX) {}

// Linux XP2 RVA 0x26c3700
void DataEntry::Write(std::ostream& out) const {
    using Simulation::MessageStream::Write;
    Write(out, 1u);
    Write(out, LabelHash);
    Write(out, DataTypes::NUM_TREE_DATA_TYPES);
    for (int index : Indices) Write(out, index);
}

// Linux XP2 RVA 0x26c3790
void DataEntry::Read(std::istream& in) {
    using Simulation::MessageStream::Read;
    unsigned version;
    int count, discarded;
    Read(in, version);
    Read(in, LabelHash);
    Read(in, count);
    for (int i = 0; i < count; ++i)
        Read(in, i < dataTypeCount ? Indices[i] : discarded);
}

} // namespace GameCore::AI::BehaviorTree
