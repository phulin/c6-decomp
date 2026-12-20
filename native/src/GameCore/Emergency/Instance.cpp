#include "GameCore/Emergency/Instance.hpp"

// Linux XP2 RVA 0x208e950
bool GameCore::Emergency::Instance::IsComplete() const {
    return bComplete;
}

// Linux XP2 RVA 0x2c4f5c0
bool GameCore::Emergency::Instance::IsExpired() const {
    return bExpired;
}
