#pragma once
#include "GameCore/Game/Economic/PlayerIndustry.hpp"
namespace GameCore::Game::Economic {
inline PlayerIndustry::PlayerIndustry()
    : m_ePlayer(PlayerTypes::NO_PLAYER), m_eResource(ResourceTypes::NO_RESOURCE), m_bDisabled(false) {}
}
