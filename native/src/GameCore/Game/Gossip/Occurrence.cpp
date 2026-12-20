#include "GameCore/Game/Gossip/Occurrence.hpp"

namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x29c8030
Occurrence::Occurrence(GossipTypes type)
    : m_eType(type), m_iGameTurn(-1), m_eViewedPlayer(PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x29c7e20
Occurrence::Occurrence(GossipTypes type, PlayerTypes player)
    : m_eType(type), m_iGameTurn(-1), m_eViewedPlayer(player) {}

} // namespace GameCore::Game::Gossip
