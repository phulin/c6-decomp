#pragma once

#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"

// Linux XP2 RVA 0x2038df0
inline int GameCore::Congress::Policy::GetTarget() const { return eTargetItem; }
