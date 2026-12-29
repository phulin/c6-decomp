#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x26d1570
inline const Technology * Feature::GetRemoveTechReference() const {
    return m_RemoveTechReference;
}

} // namespace GameCore::Definition
