#pragma once

#include "GameCore/Definition/Project.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a0f80
inline bool Project::IsSpaceRace() const {
    return m_SpaceRace;
}

} // namespace GameCore::Definition
