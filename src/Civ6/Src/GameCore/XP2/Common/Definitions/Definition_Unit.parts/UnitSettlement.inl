#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

// Linux XP2 RVA 0x1fe5270
inline bool GameCore::Definition::Unit::IsFoundCity() const {
    return m_FoundCity;
}
