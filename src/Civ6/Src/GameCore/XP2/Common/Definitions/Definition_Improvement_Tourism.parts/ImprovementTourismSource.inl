#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5e60
inline uint32 Improvement_Tourism::GetTourismSourceHash() const {
    return m_TourismSourceHash;
}

} // namespace GameCore::Definition
