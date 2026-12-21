#include "AutoVariableString.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Localization/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Game/Gossip/Occurrence.hpp"

namespace Serialization {
IStream& operator>>(IStream&, GameCore::GossipTypes&);
IStream& operator>>(IStream&, GameCore::PlayerTypes&);
OStream& operator<<(OStream&, const GameCore::GossipTypes&);
OStream& operator<<(OStream&, const GameCore::PlayerTypes&);
} // namespace Serialization

namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x29c8030
Occurrence::Occurrence(GossipTypes type)
    : m_eType(type), m_iGameTurn(-1), m_eViewedPlayer(PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x29c7e20
Occurrence::Occurrence(GossipTypes type, PlayerTypes player)
    : m_eType(type), m_iGameTurn(-1), m_eViewedPlayer(player) {}

// Linux XP2 RVA 0x29b6df0
void Occurrence::Read(Serialization::IStream& loadFrom) {
    Serialization::operator>>(loadFrom, m_eType);
    loadFrom >> m_iGameTurn;
    Serialization::operator>>(loadFrom, m_eViewedPlayer);
}

// Linux XP2 RVA 0x29b6e30
void Occurrence::Write(Serialization::OStream& saveTo) const {
    Serialization::operator<<(saveTo, m_eType);
    saveTo << m_iGameTurn;
    Serialization::operator<<(saveTo, m_eViewedPlayer);
}

} // namespace GameCore::Game::Gossip

namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x29c3a80
GameCore::GossipTypes Occurrence::GetType() const { return m_eType; }

} // namespace GameCore::Game::Gossip
