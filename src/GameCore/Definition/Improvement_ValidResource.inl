#pragma once

#include "GameCore/Definition/Improvement_ValidResource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5f50
inline const Resource * Improvement_ValidResource::GetResourceReference() const { return m_ResourceReference; }

} // namespace GameCore::Definition
