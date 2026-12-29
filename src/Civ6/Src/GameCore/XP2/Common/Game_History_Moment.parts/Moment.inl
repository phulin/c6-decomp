#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x2961170
inline GameCore::MomentTypes Moment::GetType() const {
    return m_eTypeHash;
}

// Linux XP2 RVA 0x29613e0
inline GameCore::PlayerTypes Moment::GetActingPlayerID() const {
    return m_eActingPlayerID;
}

} // namespace GameCore::Game::History
