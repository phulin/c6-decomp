#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Events {

class CacheEventStreamID {
public:
    CacheEventStreamID(unsigned int hTypeIn, unsigned int uiIDIn);
    unsigned int hType;  // 0x0
    unsigned int uiID;  // 0x4
};

struct CacheEventData {
    unsigned hType;
    unsigned hSubType;
    CacheEventStreamID kStreamID;
};

} // namespace GameCore::Events
