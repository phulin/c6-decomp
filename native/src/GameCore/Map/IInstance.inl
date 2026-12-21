#pragma once

#include "GameCore/Map/IInstance.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2004f20
inline int IInstance::GetGridWidth() const {
    return m_kConstants.m_iGridWidth;
}

} // namespace GameCore::Map
