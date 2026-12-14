#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI {

class CollectionIndexData {
public:
    CollectionIndexData();
    bool FoundItem;  // 0x0
    int IteratorIndex;  // 0x4
    int IteratorIndex2;  // 0x8
    int IteratorIndex3;  // 0xc
};

} // namespace GameCore::AI
