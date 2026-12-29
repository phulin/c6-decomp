#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a5c5b0
inline const Instance & Cities::GetPlayer() const {
    return *m_pPlayer;
}

} // namespace GameCore::Player
