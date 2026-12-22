#include "GameCore/Game/Gossip/Manager.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 3;

// Linux XP2 RVA 0x29b1160
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::Manager& value) {
    stream << CurrentVersion;
    stream << value.m_gossipItems;
    stream << value.m_turnVisibilities;
    stream << value.m_queuedGossips;
    return stream;
}

} // namespace Serialization
