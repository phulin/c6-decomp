#pragma once

#include "GameCore/Random.hpp"

namespace GameCore {

// Linux XP2 RVA 0x2662080
inline void Random::SetSynchronous(bool value) { m_bSynchronous = value; }

} // namespace GameCore
