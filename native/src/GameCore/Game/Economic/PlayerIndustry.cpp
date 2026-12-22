#include "GameCore/Game/Economic/PlayerIndustry.hpp"

namespace GameCore::Game::Economic {

// Linux XP2 RVA 0x264cb80
PlayerIndustry::PlayerIndustry()
    : m_ePlayer(PlayerTypes::NO_PLAYER), m_eResource(ResourceTypes::NO_RESOURCE), m_bDisabled(false) {}

} // namespace GameCore::Game::Economic
