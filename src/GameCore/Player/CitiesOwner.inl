#pragma once

#include "GameCore/Player/Cities.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a5c5b0
inline const Instance & Cities::GetPlayer() const {
    return *m_pPlayer;
}

} // namespace GameCore::Player
