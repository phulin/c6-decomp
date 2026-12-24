#pragma once

#include "GameCore/Formation/Movement.hpp"

namespace GameCore::Formation {

// Linux XP2 RVA 0x2142ae0
inline Movement & Movement::GetInstance() { return ms_kInstance; }

} // namespace GameCore::Formation
