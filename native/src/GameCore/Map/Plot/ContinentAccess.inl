#pragma once

#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x20f3320
inline GameCore::ContinentTypes Plot::Instance::GetContinentType() const {
    return m_kConstants.m_eContinentType;
}

} // namespace GameCore::Map
