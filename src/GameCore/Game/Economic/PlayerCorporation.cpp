#include "GameCore/Game/Economic/PlayerCorporation.hpp"

extern template const char* const String::Base<String::UTF8>::EmptyString;

namespace GameCore::Game::Economic {

// Linux XP2 RVA 0x264cc20
PlayerCorporation::PlayerCorporation()
    : m_ePlayer(GameCore::PlayerTypes::NO_PLAYER),
      m_eResource(GameCore::ResourceTypes::NO_RESOURCE),
      m_bDisabled(false),
      m_kLocation(),
      m_sName(String::Base<String::UTF8>::EmptyString) {}

} // namespace GameCore::Game::Economic
