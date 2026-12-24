#pragma once

#include "GameCore/Definition/District.hpp"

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
