#include "GameCore/Game/Gossip/TurnVisibility.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Espionage.hpp"

namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x2756c90
TurnVisibility::TurnVisibility(const TurnVisibility& rhs)
    : m_iTurn(rhs.m_iTurn), m_cViewingPlayer(rhs.m_cViewingPlayer),
      m_cViewedPlayer(rhs.m_cViewedPlayer), m_cVisibility(rhs.m_cVisibility),
      m_cSource(rhs.m_cSource), m_iSourceNameIndex(rhs.m_iSourceNameIndex) {}

// Linux XP2 RVA 0x2756a20
TurnVisibility::TurnVisibility() : m_iTurn(0), m_cViewingPlayer(-1), m_cViewedPlayer(-1),
      m_cVisibility(-1), m_cSource(-1), m_iSourceNameIndex(-1) {}

// Linux XP2 RVA 0x2756fb0
int TurnVisibility::GetTurn() const {
    return m_iTurn;
}

// Linux XP2 RVA 0x29b3160
void TurnVisibility::SetTurn(int iNewValue) {
    m_iTurn = iNewValue;
}

// Linux XP2 RVA 0x2756fc0
GameCore::PlayerTypes TurnVisibility::GetViewingPlayer() const {
    return static_cast<GameCore::PlayerTypes>(m_cViewingPlayer);
}

// Linux XP2 RVA 0x29b3170
void TurnVisibility::SetViewingPlayer(GameCore::PlayerTypes eNewValue) {
    m_cViewingPlayer = static_cast<char>(eNewValue);
}

// Linux XP2 RVA 0x2756fd0
GameCore::PlayerTypes TurnVisibility::GetViewedPlayer() const {
    return static_cast<GameCore::PlayerTypes>(m_cViewedPlayer);
}

// Linux XP2 RVA 0x29b3180
void TurnVisibility::SetViewedPlayer(GameCore::PlayerTypes eNewValue) {
    m_cViewedPlayer = static_cast<char>(eNewValue);
}

// Linux XP2 RVA 0x2756e20
int TurnVisibility::GetVisibility() const {
    return m_cVisibility;
}

// Linux XP2 RVA 0x29b3190
void TurnVisibility::SetVisibility(GameCore::DiplomaticVisibilityTypes eNewValue) {
    m_cVisibility = static_cast<char>(eNewValue);
}

// Linux XP2 RVA 0x29b3130
GameCore::DiplomaticVisibilitySources TurnVisibility::GetSource() const noexcept {
    return static_cast<GameCore::DiplomaticVisibilitySources>(m_cSource);
}

// Linux XP2 RVA 0x29b31a0
void TurnVisibility::SetSource(GameCore::DiplomaticVisibilitySources eNewValue) {
    m_cSource = static_cast<char>(eNewValue);
}

// Linux XP2 RVA 0x29b3140
int TurnVisibility::GetSourceNameIndex() const {
    return m_iSourceNameIndex;
}

// Linux XP2 RVA 0x29b31b0
void TurnVisibility::SetSourceNameIndex(int iNewValue) {
    m_iSourceNameIndex = iNewValue;
}

} // namespace GameCore::Game::Gossip
