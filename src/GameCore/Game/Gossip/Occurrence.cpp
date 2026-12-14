#include "GameCore/Game/Gossip/Occurrence.hpp"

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
