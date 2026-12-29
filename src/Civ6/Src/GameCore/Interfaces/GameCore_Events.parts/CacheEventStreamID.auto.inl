#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
namespace GameCore::Events {
inline CacheEventStreamID::CacheEventStreamID(uint hTypeIn, uint uiIDIn) {
    hType = hTypeIn;
    uiID = uiIDIn;
}
}
