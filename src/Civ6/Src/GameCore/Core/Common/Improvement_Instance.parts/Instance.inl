#pragma once

#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2421440
inline bool Instance::IsValid() const { return m_pkOwner != nullptr; }

} // namespace GameCore::Map::Improvement
