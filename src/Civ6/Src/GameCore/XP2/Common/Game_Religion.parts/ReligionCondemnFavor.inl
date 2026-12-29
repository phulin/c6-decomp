#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x2d930d0
inline int ReligionData::GetAnyoneCondemnsFavor() const {
    return m_iAnyoneCondemnsFavor;
}

} // namespace GameCore::Game
