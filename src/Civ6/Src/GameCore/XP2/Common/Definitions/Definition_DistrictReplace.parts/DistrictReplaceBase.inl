#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20dd960
inline const District * DistrictReplace::GetBaseDistrictReference() const { return m_BaseDistrictReference; }

} // namespace GameCore::Definition
