#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"

// Linux XP2 RVA 0x1fe2840
inline uint32 GameCore::Definition::Project::GetTypeHash() const {
    return m_ProjectTypeHash;
}
