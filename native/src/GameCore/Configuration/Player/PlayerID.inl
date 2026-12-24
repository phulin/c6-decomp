#pragma once

#include "GameCore/Configuration/Player/Instance.hpp"

// Linux XP2 RVA 0x263d860
inline GameCore::PlayerTypes GameCore::Configuration::Player::Instance::GetID() const { return m_eID; }
