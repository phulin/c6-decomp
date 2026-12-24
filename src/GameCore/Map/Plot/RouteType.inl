#pragma once

#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x242d6a0
inline GameCore::RouteTypes Plot::Instance::GetRouteType() const {
    return static_cast<RouteTypes>(m_kVariants.m_eRouteType);
}

} // namespace GameCore::Map
