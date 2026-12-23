#pragma once

#include "GameCore/Emergency/Instance.hpp"

namespace GameCore::Emergency {

// Linux XP2 RVA 0x206dd50
inline GameCore::PlayerTypes Instance::GetTarget() const {
    return eTarget;
}

} // namespace GameCore::Emergency
