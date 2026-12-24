#pragma once

#include "GameCore/SharedParameters/Instance.hpp"

namespace GameCore::SharedParameters {

// Linux XP2 RVA 0x2d9c430
inline uint Instance::GetModifiers() const { return uiModifiers; }

} // namespace GameCore::SharedParameters
