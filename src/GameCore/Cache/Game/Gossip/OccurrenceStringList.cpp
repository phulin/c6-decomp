#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Game/Gossip/OccurrenceStringList.hpp"

namespace GameCore::Cache::Game::Gossip {

// Linux XP2 RVA 0x2755ff0
void OccurrenceStringList::SetViewedPlayer(GameCore::PlayerTypes ePlayer) {
    if (m_eViewedPlayer == ePlayer) return;
    m_eViewedPlayer = ePlayer;
    clear();
}

// Linux XP2 RVA 0x2755fe0
void OccurrenceStringList::SetViewingPlayer(GameCore::PlayerTypes ePlayer) {
    if (m_eViewingPlayer == ePlayer) return;
    m_eViewingPlayer = ePlayer;
    clear();
}

} // namespace GameCore::Cache::Game::Gossip
