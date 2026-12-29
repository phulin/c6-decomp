#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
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
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Game::Gossip {
inline AutoVariableString TurnVisibility::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iTurn = %i, m_cViewingPlayer = %i, m_cViewedPlayer = %i, m_cVisibility = %i, m_cSource = %i, m_iSourceNameIndex = %i",
        GetTurn(), GetViewingPlayer(), GetViewedPlayer(), GetVisibility(), GetSource(),
        GetSourceNameIndex());
    return text;
}
}
