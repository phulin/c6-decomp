#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class CollectionIndexData {
public:
    // XP2 declaration 0x20e8bd0
    CollectionIndexData();
private:
    bool FoundItem;  // 0x0
    int IteratorIndex;  // 0x4
    int IteratorIndex2;  // 0x8
    int IteratorIndex3;  // 0xc
};

} // namespace xp2::GameCore::AI
