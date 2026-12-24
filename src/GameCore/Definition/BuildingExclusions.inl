#pragma once

#include "GameCore/Definition/Building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe52f0
inline const MutuallyExclusiveBuildingReferenceCollection & Building::GetMutuallyExclusiveBuildingReference() const {
    return m_MutuallyExclusiveBuildingReference;
}

} // namespace GameCore::Definition
