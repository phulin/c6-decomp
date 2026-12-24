#pragma once

#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x242e6d0
inline GameCore::PlayerTypes Plot::Instance::GetImprovementOwner() const {
    return static_cast<GameCore::PlayerTypes>(m_kVariants.m_eImprovementOwner);
}

} // namespace GameCore::Map
