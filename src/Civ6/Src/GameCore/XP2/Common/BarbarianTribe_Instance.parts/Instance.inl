#pragma once

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x263ce50
inline int Instance::GetTribeIndex() const { return m_tribeIndex; }

// Linux XP2 RVA 0x263ce60
inline int Instance::GetConversionPoints() const { return m_iConversionPoints; }

// Linux XP2 RVA 0x263d420
inline bool Instance::IsAlive() const { return m_living; }

// Linux XP2 RVA 0x2708f30
inline GameCore::BarbarianNameTypes Instance::GetTribeNameType() const { return m_tribeName; }

// Linux XP2 RVA 0x263e070
inline int Instance::GetLocalFoodYield() const { return m_iLocalFoodYield; }

// Linux XP2 RVA 0x263e010
inline const ::Data::TypedVariantMap & Instance::GetDynamicProperties() const { return m_kProperties; }

} // namespace GameCore::Barbarian
