#include "GameCore/Game/Gossip/TurnVisibility.hpp"
#include "GameCore/Game/Gossip/TurnVisibility.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "au/GameCore/Game/Gossip/TurnVisibility.cpp.h"

namespace GameCore::Game::Gossip {





















// Linux XP2 RVA 0x29b38b0
AutoVariableString TurnVisibility::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iTurn = %i, m_cViewingPlayer = %i, m_cViewedPlayer = %i, m_cVisibility = %i, m_cSource = %i, m_iSourceNameIndex = %i",
        GetTurn(), GetViewingPlayer(), GetViewedPlayer(), GetVisibility(), GetSource(),
        GetSourceNameIndex());
    return text;
}

} // namespace GameCore::Game::Gossip

// Linux XP2 RVA 0x29b2d20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Gossip::TurnVisibility & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
