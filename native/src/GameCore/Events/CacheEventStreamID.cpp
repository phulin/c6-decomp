#include "GameCore/Events/CacheEventStreamID.hpp"

namespace GameCore::Events {

// Linux XP2 RVA 0x2707010
CacheEventStreamID::CacheEventStreamID(uint hTypeIn, uint uiIDIn) {
    hType = hTypeIn;
    uiID = uiIDIn;
}

} // namespace GameCore::Events
