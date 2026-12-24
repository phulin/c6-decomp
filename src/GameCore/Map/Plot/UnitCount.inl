#pragma once

#include "GameCore/Map/Plot/Instance.hpp"

// Linux XP2 RVA 0x213d220
inline int GameCore::Map::Plot::Instance::GetUnitCount() const {
    return m_kVariants.m_cUnitCount;
}
