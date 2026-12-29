#pragma once

#include "Civ6/Src/GameCore/Shared/Random.h"

namespace GameCore {

// Linux XP2 RVA 0x2662080
inline void Random::SetSynchronous(bool value) { m_bSynchronous = value; }

} // namespace GameCore
