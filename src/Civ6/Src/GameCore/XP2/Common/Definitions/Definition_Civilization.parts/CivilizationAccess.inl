#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x25e6f70
inline uint32 Civilization::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x28e8a50
inline const char* Civilization::GetStartingCivilizationLevelType() const {
    return m_StartingCivilizationLevelType.c_str();
}

} // namespace GameCore::Definition
