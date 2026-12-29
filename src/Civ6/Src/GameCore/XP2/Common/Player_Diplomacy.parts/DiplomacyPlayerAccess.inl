#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x27cf1e0
inline const Instance & Diplomacy::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2ab6e00
inline Instance & Diplomacy::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player
