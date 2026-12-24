#pragma once

#include "GameCore/Congress/Policy.hpp"

// Linux XP2 RVA 0x2038df0
inline int GameCore::Congress::Policy::GetTarget() const { return eTargetItem; }
