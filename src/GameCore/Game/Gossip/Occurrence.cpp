#include "GameCore/Game/Gossip/Occurrence.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x29b3850
std::string Occurrence::toString() const {
    std::string text;
    text.reserve(256);
    text += "m_eType = " + std::to_string(static_cast<std::int32_t>(m_eType));
    text += ", m_iGameTurn = " + std::to_string(m_iGameTurn);
    text += ", m_eViewedPlayer = " + std::to_string(static_cast<int>(m_eViewedPlayer));
    return text;
}

} // namespace GameCore::Game::Gossip

// Linux XP2 RVA 0x29b2cd0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::Game::Gossip::Occurrence& event) {
    const auto text = event.toString();
    out.append(text.data(), text.size());
    return out;
}

namespace GameCore::Game::Gossip {

void Input::Version() {
    int version;
    Simulation::MessageStream::Read(in, version);
    if (version != payloadVersion) throw std::runtime_error("unsupported gossip version");
}

void Input::operator()(GossipTypes& type) { Serialization::operator>>(in, type); }

void Input::operator()(std::string& text) { Simulation::MessageStream::ReadString(in, text); }

void Output::Version() { Simulation::MessageStream::Write(out, payloadVersion); }

void Output::operator()(const GossipTypes& type) { Serialization::operator<<(out, type); }

void Output::operator()(const std::string& text) { Simulation::MessageStream::WriteString(out, text); }

// Linux XP2 RVA 0x29c8030
Occurrence::Occurrence(GossipTypes type)
    : m_eType(type), m_iGameTurn(-1), m_eViewedPlayer{-1} {}

// Linux XP2 RVA 0x29c7e20
Occurrence::Occurrence(GossipTypes type, PlayerTypes player)
    : m_eType(type), m_iGameTurn(-1), m_eViewedPlayer(player) {}

// Linux XP2 RVA 0x29c3a80
GossipTypes Occurrence::GetType() const { return m_eType; }

// Linux XP2 RVA 0x29b6df0
void Occurrence::Read(Input& in) {
    in(m_eType);
    in(m_iGameTurn);
    in(m_eViewedPlayer);
}

// Linux XP2 RVA 0x29b6e30
void Occurrence::Write(Output& out) const {
    out(m_eType);
    out(m_iGameTurn);
    out(m_eViewedPlayer);
}

} // namespace GameCore::Game::Gossip
