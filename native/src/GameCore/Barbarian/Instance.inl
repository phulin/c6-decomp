#pragma once

#include "GameCore/Barbarian/Instance.hpp"

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x263ce50
inline int Instance::GetTribeIndex() const { return m_tribeIndex; }

// Linux XP2 RVA 0x263ce60
inline int Instance::GetConversionPoints() const { return m_iConversionPoints; }

// Linux XP2 RVA 0x263d420
inline bool Instance::IsAlive() const { return m_living; }

} // namespace GameCore::Barbarian
