#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"

namespace GameCore::Formation {

// Linux XP2 RVA 0x2142ae0
inline Movement & Movement::GetInstance() { return ms_kInstance; }

} // namespace GameCore::Formation
