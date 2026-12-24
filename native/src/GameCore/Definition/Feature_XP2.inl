#pragma once

#include "GameCore/Definition/Feature_XP2.hpp"

// Linux XP2 RVA 0x2dd94b0
inline bool GameCore::Definition::Feature_XP2::IsEruptable() const {
    return m_Eruptable;
}
