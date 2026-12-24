#pragma once

#include "GameCore/Definition/Project.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe28d0
inline const District * Project::GetPrereqDistrictReference() const {
    return m_PrereqDistrictReference;
}

} // namespace GameCore::Definition
