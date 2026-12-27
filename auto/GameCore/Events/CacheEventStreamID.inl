#pragma once
#include "GameCore/Events/CacheEventStreamID.hpp"
namespace GameCore::Events {
inline CacheEventStreamID::CacheEventStreamID(uint hTypeIn, uint uiIDIn) {
    hType = hTypeIn;
    uiID = uiIDIn;
}
}
