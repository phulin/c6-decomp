#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20dd920
inline const DistrictReplaceReferenceCollection & District::GetReplacesCollection() const {
    return m_ReplacesCollection;
}

// Linux XP2 RVA 0x28bcf20
inline bool District::IsCaptureRemovesDistrict() const {
    return m_CaptureRemovesDistrict;
}

} // namespace GameCore::Definition
