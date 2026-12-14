#include "GameCore/Events/CacheEventStreamID.hpp"

namespace GameCore::Events {

// Linux XP2 RVA 0x2707010
CacheEventStreamID::CacheEventStreamID(unsigned int hTypeIn, unsigned int uiIDIn) {
    hType = hTypeIn;
    uiID = uiIDIn;
}

} // namespace GameCore::Events
