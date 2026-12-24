#pragma once

#include "GameCore/Barbarian/Instance.hpp"

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x263ce50
inline int Instance::GetTribeIndex() const { return m_tribeIndex; }

// Linux XP2 RVA 0x263ce60
inline int Instance::GetConversionPoints() const { return m_iConversionPoints; }

// Linux XP2 RVA 0x263d420
inline bool Instance::IsAlive() const { return m_living; }

// Linux XP2 RVA 0x2708f30
inline GameCore::BarbarianNameTypes Instance::GetTribeNameType() const { return m_tribeName; }

} // namespace GameCore::Barbarian
