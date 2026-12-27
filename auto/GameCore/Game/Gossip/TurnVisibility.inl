#pragma once
#include "GameCore/Game/Gossip/TurnVisibility.hpp"
#include "GameCore/Game/Gossip/TurnVisibility.inl"
namespace GameCore::Game::Gossip {
inline int TurnVisibility::GetTurn() const {
    return m_iTurn;
}
}
namespace GameCore::Game::Gossip {
inline void TurnVisibility::SetTurn(int iNewValue) {
    m_iTurn = iNewValue;
}
}
namespace GameCore::Game::Gossip {
inline GameCore::PlayerTypes TurnVisibility::GetViewingPlayer() const {
    return static_cast<GameCore::PlayerTypes>(m_cViewingPlayer);
}
}
namespace GameCore::Game::Gossip {
inline void TurnVisibility::SetViewingPlayer(GameCore::PlayerTypes eNewValue) {
    m_cViewingPlayer = static_cast<char>(eNewValue);
}
}
namespace GameCore::Game::Gossip {
inline void TurnVisibility::SetViewedPlayer(GameCore::PlayerTypes eNewValue) {
    m_cViewedPlayer = static_cast<char>(eNewValue);
}
}
namespace GameCore::Game::Gossip {
inline void TurnVisibility::SetVisibility(GameCore::DiplomaticVisibilityTypes eNewValue) {
    m_cVisibility = static_cast<char>(eNewValue);
}
}
namespace GameCore::Game::Gossip {
inline GameCore::DiplomaticVisibilitySources TurnVisibility::GetSource() const noexcept {
    return static_cast<GameCore::DiplomaticVisibilitySources>(m_cSource);
}
}
namespace GameCore::Game::Gossip {
inline void TurnVisibility::SetSource(GameCore::DiplomaticVisibilitySources eNewValue) {
    m_cSource = static_cast<char>(eNewValue);
}
}
namespace GameCore::Game::Gossip {
inline int TurnVisibility::GetSourceNameIndex() const {
    return m_iSourceNameIndex;
}
}
namespace GameCore::Game::Gossip {
inline void TurnVisibility::SetSourceNameIndex(int iNewValue) {
    m_iSourceNameIndex = iNewValue;
}
}
