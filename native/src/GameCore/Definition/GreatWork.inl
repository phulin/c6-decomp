#pragma once

#include "GameCore/Definition/GreatWork.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22d8d70
inline uint32 GreatWork::GetTypeHash() const {
    return m_GreatWorkTypeHash;
}

// Linux XP2 RVA 0x26d7520
inline const BuildingReferenceCollection & GreatWork::GetBuildingCollection() const {
    return m_BuildingCollection;
}

} // namespace GameCore::Definition
