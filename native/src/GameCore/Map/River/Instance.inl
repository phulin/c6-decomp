#pragma once

#include "GameCore/Map/River/Instance.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d61470
inline int River::Instance::GetID() const {
    return m_iRiverID;
}

// Linux XP2 RVA 0x2d66ff0
inline GameCore::NamedRiverTypes River::Instance::GetType() const {
    return m_eRiver;
}

// Linux XP2 RVA 0x2d67010
inline const String::Basic & River::Instance::GetCustomName() const {
    return m_szCustomName;
}

} // namespace GameCore::Map
