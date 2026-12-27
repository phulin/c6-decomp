#include "AutoVariableString.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Localization/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Game/Gossip/Occurrence.hpp"
#include "GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "String/BasicT.inl"
#include "Types/ptr64.inl"
#include "GameCore/Game/Gossip/OccurrenceFactories.inl"

namespace Serialization {
IStream& operator>>(IStream&, GameCore::GossipTypes&);
IStream& operator>>(IStream&, GameCore::PlayerTypes&);
OStream& operator<<(OStream&, const GameCore::GossipTypes&);
OStream& operator<<(OStream&, const GameCore::PlayerTypes&);
} // namespace Serialization

namespace GameCore::Game::Gossip {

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

// Linux XP2 RVA 0x29c3a80
GameCore::GossipTypes Occurrence::GetType() const { return m_eType; }

// Linux XP2 RVA 0x29b3850
AutoVariableString Occurrence::toString() const {
    AutoVariableString returnVal;
    returnVal.reserve(0x100);
    returnVal.sprintf("m_eType = %i, m_iGameTurn = %i, m_eViewedPlayer = %i",
                      m_eType, m_iGameTurn, m_eViewedPlayer);
    return returnVal;
}

} // namespace GameCore::Game::Gossip
