#pragma once

#include "XP2/Types.hpp"

#include <array>
#include <iosfwd>

namespace GameCore::AI::BehaviorTree {

enum class DataTypes : int {
    UNIT_LIST, TECH_LIST, BUILDING_LIST, INT_DATA, BOOL_DATA, MAP_POINT_DATA,
    STRING_DATA, IMPROVEMENT_LIST, ID_LIST, FIXED_POINT_DATA, DISTRICT_LIST,
    CIVICS_LIST, NUM_TREE_DATA_TYPES
};

inline constexpr int dataTypeCount = static_cast<int>(DataTypes::NUM_TREE_DATA_TYPES);

class DataEntry {
public:
    explicit DataEntry(unsigned stringHash);
    DataEntry();
    void Write(Serialization::OStream& stream) const;
    void Read(Serialization::IStream& stream);

    static constexpr int UNINITIALIZED_INDEX = -1;
    unsigned LabelHash;
    std::array<int, dataTypeCount> Indices;
};

} // namespace GameCore::AI::BehaviorTree
