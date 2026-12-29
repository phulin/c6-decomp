#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

// Linux XP2 RVA 0x1fcd190
inline const GameCore::Player::Resources & GameCore::Player::Instance::GetResources() const {
    return *m_pkResources;
}
