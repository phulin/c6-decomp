#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.h"

// Linux XP2 RVA 0x2dd94b0
inline bool GameCore::Definition::Feature_XP2::IsEruptable() const {
    return m_Eruptable;
}

// Linux XP2 RVA 0x2974e10
inline bool GameCore::Definition::Feature_XP2::IsValidForReplacement() const {
    return m_ValidForReplacement;
}
