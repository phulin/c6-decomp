#pragma once

#include "GameCore/Map/Improvement/Instance.hpp"

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2421440
inline bool Instance::IsValid() const { return m_pkOwner != nullptr; }

} // namespace GameCore::Map::Improvement
