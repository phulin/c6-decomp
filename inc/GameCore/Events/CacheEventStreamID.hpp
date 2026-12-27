#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Events {

struct CacheEventStreamID {
    uint hType;
    uint uiID;
    CacheEventStreamID();
    // XP2 declaration 0x2707010
    CacheEventStreamID(uint hTypeIn, uint uiIDIn);
};

} // namespace GameCore::Events
