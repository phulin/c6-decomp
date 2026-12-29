#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5f50
inline const Resource * Improvement_ValidResource::GetResourceReference() const { return m_ResourceReference; }

} // namespace GameCore::Definition
