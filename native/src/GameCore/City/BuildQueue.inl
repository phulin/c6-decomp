#pragma once

#include "GameCore/City/BuildQueue.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x1fe6ee0
inline GameCore::City::BuildQueueType & BuildQueue::GetQueue() {
    return *this;
}

// Linux XP2 RVA 0x1fe6b80
inline const GameCore::City::BuildQueueType & BuildQueue::GetQueue() const {
    return *this;
}

} // namespace GameCore::City
