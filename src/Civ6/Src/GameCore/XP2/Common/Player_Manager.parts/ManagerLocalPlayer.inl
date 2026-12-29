#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2667920
inline PlayerTypes Manager::GetLocalPlayer() const { return m_eLocalPlayer; }

} // namespace GameCore::Player
