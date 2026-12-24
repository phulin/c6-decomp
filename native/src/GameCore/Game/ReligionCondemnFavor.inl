#pragma once

#include "GameCore/Game/ReligionData.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2d930d0
inline int ReligionData::GetAnyoneCondemnsFavor() const {
    return m_iAnyoneCondemnsFavor;
}

} // namespace GameCore::Game
