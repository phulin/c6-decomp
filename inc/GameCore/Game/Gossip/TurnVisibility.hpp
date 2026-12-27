#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/DiplomaticVisibilitySources.hpp"
#include "GameCore/DiplomaticVisibilityTypes.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::Gossip {

class TurnVisibility {
    unsigned short m_iTurn;
    char m_cViewingPlayer;
    char m_cViewedPlayer;
    char m_cVisibility;
    char m_cSource;
    int m_iSourceNameIndex;
public:
    // XP2 declaration 0x2756a20
    TurnVisibility();
    // XP2 declaration 0x2756c90
    TurnVisibility(const GameCore::Game::Gossip::TurnVisibility & rhs);
    // XP2 declaration 0x2756fb0
    int GetTurn() const;
    // XP2 declaration 0x29b3160
    void SetTurn(int iNewValue);
    // XP2 declaration 0x2756fc0
    GameCore::PlayerTypes GetViewingPlayer() const;
    // XP2 declaration 0x29b3170
    void SetViewingPlayer(GameCore::PlayerTypes eNewValue);
    // XP2 declaration 0x2756fd0
    GameCore::PlayerTypes GetViewedPlayer() const;
    // XP2 declaration 0x29b3180
    void SetViewedPlayer(GameCore::PlayerTypes eNewValue);
    // XP2 declaration 0x2756e20
    int GetVisibility() const;
    // XP2 declaration 0x29b3190
    void SetVisibility(GameCore::DiplomaticVisibilityTypes eNewValue);
    // XP2 declaration 0x29b3130
    GameCore::DiplomaticVisibilitySources GetSource() const noexcept;
    // XP2 declaration 0x29b31a0
    void SetSource(GameCore::DiplomaticVisibilitySources eNewValue);
    // XP2 declaration 0x29b3140
    int GetSourceNameIndex() const;
    // XP2 declaration 0x29b31b0
    void SetSourceNameIndex(int iNewValue);
    // XP2 declaration 0x29b38b0
    AutoVariableString toString() const;
};

} // namespace GameCore::Game::Gossip
