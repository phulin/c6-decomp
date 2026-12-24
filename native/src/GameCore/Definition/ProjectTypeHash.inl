#pragma once

#include "GameCore/Definition/Project.hpp"

// Linux XP2 RVA 0x1fe2840
inline uint32 GameCore::Definition::Project::GetTypeHash() const {
    return m_ProjectTypeHash;
}
