#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe52f0
inline const MutuallyExclusiveBuildingReferenceCollection & Building::GetMutuallyExclusiveBuildingReference() const {
    return m_MutuallyExclusiveBuildingReference;
}

} // namespace GameCore::Definition
