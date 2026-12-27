#pragma once
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"
namespace GameCore::Game::Economic {
inline ResourceMonopolySummary::ResourceMonopolySummary()
    : m_ePlayer(PlayerTypes::NO_PLAYER), m_iResourceAmount(0) {}
}
