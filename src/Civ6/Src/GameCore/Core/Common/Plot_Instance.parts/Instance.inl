#pragma once

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x1fe2410
inline GameCore::FeatureTypes Instance::GetFeatureType() const {
    return static_cast<FeatureTypes>(m_kVariants.m_eFeatureType);
}

// Linux XP2 RVA 0x2cc9e30
inline bool Instance::IsOpenGround() const {
    return !IsHills() && !IsMountain() && !IsCanyon() && !m_kConstants.m_bRoughFeature;
}

// Linux XP2 RVA 0x2cc9e70
inline bool Instance::IsRoughGround() const {
    return IsHills() || IsMountain() || IsCanyon() || m_kConstants.m_bRoughFeature;
}

// Linux XP2 RVA 0x1fe2430
inline GameCore::ImprovementTypes Instance::GetImprovementType() const {
    return static_cast<GameCore::ImprovementTypes>(m_kVariants.m_eImprovementType);
}

// Linux XP2 RVA 0x1fe24c0
inline bool Instance::IsImpassable() const {
    return m_kConstants.m_bIsImpassable;
}

// Linux XP2 RVA 0x20e3580
inline bool Instance::IsMountain() const {
    return m_kConstants.m_eTerrainType == 2 || m_kConstants.m_eTerrainType == 5 ||
           m_kConstants.m_eTerrainType == 8 || m_kConstants.m_eTerrainType == 11 ||
           m_kConstants.m_eTerrainType == 14;
}

// Linux XP2 RVA 0x1fcd1a0
inline GameCore::ResourceTypes Instance::GetResourceType() const {
    return static_cast<ResourceTypes>(m_kVariants.m_eResourceType);
}

// Linux XP2 RVA 0x20f31b0
inline int Instance::GetX() const {
    return m_kConstants.m_iX;
}

// Linux XP2 RVA 0x20f31c0
inline int Instance::GetY() const {
    return m_kConstants.m_iY;
}

// Linux XP2 RVA 0x1fe2440
inline bool Instance::IsImprovementPillaged() const {
    return m_kVariants.m_bImprovementPillaged;
}

// Linux XP2 RVA 0x212a1c0
inline int Instance::GetResourceCount() const {
    return m_kVariants.m_iResourceNum;
}

// Linux XP2 RVA 0x20ded90
inline bool Instance::IsRiver() const {
    return m_kConstants.m_iRiverCrossingCount > 0;
}

} // namespace GameCore::Map::Plot
