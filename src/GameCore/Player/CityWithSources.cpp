#include "GameCore/Player/CityWithSources.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2af4de0
CityWithSources::CityWithSources()
    : m_ePlayer(PlayerTypes(-1)), m_uiID(0), m_iExpireTurn(0) {}

} // namespace GameCore::Player
