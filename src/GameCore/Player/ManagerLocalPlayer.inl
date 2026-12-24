#pragma once

#include "GameCore/Player/Manager.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2667920
inline PlayerTypes Manager::GetLocalPlayer() const { return m_eLocalPlayer; }

} // namespace GameCore::Player
