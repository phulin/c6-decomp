#include "GameCore/Events/EventData.hpp"

namespace GameCore::Events {

// Linux XP2 RVA 0x27248c0
EventData::EventData(uint hWantType) {
    hType = hWantType;
}

} // namespace GameCore::Events
