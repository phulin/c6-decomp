#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a0f80
inline bool Project::IsSpaceRace() const {
    return m_SpaceRace;
}

} // namespace GameCore::Definition
