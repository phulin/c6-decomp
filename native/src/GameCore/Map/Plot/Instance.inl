#pragma once

#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2cc9e30
inline bool Instance::IsOpenGround() const {
    return !IsHills() && !IsMountain() && !IsCanyon() && !m_kConstants.m_bRoughFeature;
}

// Linux XP2 RVA 0x2cc9e70
inline bool Instance::IsRoughGround() const {
    return IsHills() || IsMountain() || IsCanyon() || m_kConstants.m_bRoughFeature;
}

} // namespace GameCore::Map::Plot
