#pragma once

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

// Linux XP2 RVA 0x1fe5460
inline TrackedValue& GameAttribute::Modifier() { return m_Modifier; }
