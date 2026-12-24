#pragma once

#include "GameCore/Definition/DistrictReplace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20dd960
inline const District * DistrictReplace::GetBaseDistrictReference() const { return m_BaseDistrictReference; }

} // namespace GameCore::Definition
