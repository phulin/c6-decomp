#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_CitizenYieldChange.h"

// Linux XP2 RVA 0x2bf6990
inline uint32 GameCore::Definition::Building_CitizenYieldChange::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}

// Linux XP2 RVA 0x2bf69a0
inline int32 GameCore::Definition::Building_CitizenYieldChange::GetYieldChange() const {
    return m_YieldChange;
}
