#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"

// Linux XP2 RVA 0x206df20
inline uint32 GameCore::Definition::Victory::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2a34ad0
inline bool GameCore::Definition::Victory::IsRequiresMultipleTeams() const {
    return m_RequiresMultipleTeams;
}
