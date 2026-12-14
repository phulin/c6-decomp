#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Events {

class CacheEventStreamID {
public:
    // XP2 declaration 0x2707010
    CacheEventStreamID(unsigned int hTypeIn, unsigned int uiIDIn);
private:
    unsigned int hType;  // 0x0
    unsigned int uiID;  // 0x4
};

} // namespace xp2::GameCore::Events
