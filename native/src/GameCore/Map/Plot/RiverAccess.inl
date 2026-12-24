#pragma once

#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x26b0f80
inline bool Instance::IsRiverCrossing(GameCore::DirectionTypes eIndex) const {
    return eIndex != DirectionTypes::NO_DIRECTION && (m_kConstants.m_cRiverCrossing & (1u << static_cast<uint>(eIndex)));
}

} // namespace GameCore::Map::Plot
