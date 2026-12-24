#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"

namespace GameCore::Game::Economic {

// Linux XP2 RVA 0x264f800
ResourceMonopolySummary::ResourceMonopolySummary()
    : m_ePlayer(PlayerTypes::NO_PLAYER), m_iResourceAmount(0) {}

} // namespace GameCore::Game::Economic
