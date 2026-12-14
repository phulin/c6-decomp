#include "GameCore/Events/EventData.hpp"

namespace GameCore::Events {

// Linux XP2 RVA 0x27248c0
EventData::EventData(unsigned int hWantType) {
    hType = hWantType;
}

} // namespace GameCore::Events
