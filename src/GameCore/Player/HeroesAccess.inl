#pragma once

#include "GameCore/Player/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x265a690
inline const Heroes& Instance::GetHeroes() const {
    return *m_pkHeroes;
}

} // namespace GameCore::Player
