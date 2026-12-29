#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

// Linux XP2 RVA 0x263d860
inline GameCore::PlayerTypes GameCore::Configuration::Player::Instance::GetID() const { return m_eID; }
