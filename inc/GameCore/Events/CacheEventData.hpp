#pragma once

#include "Libraries.hpp"

#include "GameCore/Events/CacheEventStreamID.hpp"
#include "uint.hpp"

namespace GameCore::Events {

struct CacheEventData {
    uint hType;
    uint hSubType;
    GameCore::Events::CacheEventStreamID kStreamID;
};

} // namespace GameCore::Events
