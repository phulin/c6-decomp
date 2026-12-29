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

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
namespace GameCore::Game::History {
inline GameCore::PlotCoord Moment::GetActionPlot() const {
    return m_kActionPlot;
}
}
namespace GameCore::Game::History {
inline int Moment::GetTurn() const {
    return m_iTurn;
}
}
namespace GameCore::Game::History {
inline GameCore::EraTypes Moment::GetGameEra() const {
    return m_eGameEra;
}
}
namespace GameCore::Game::History {
inline int Moment::GetID() const {
    return m_iID;
}
}
namespace GameCore::Game::History {
inline GameCore::LocalizationString Moment::GetCityName() const {
    return m_kCityName;
}
}
inline void GameCore::Game::History::Moment::SetHasEverBeenCommemorated(bool bEverCommemorated) {
    this->m_bHasEverBeenCommemorated = bEverCommemorated;
}
namespace GameCore::Game::History {
inline void Moment::SetEraScore(int iEraScore) {
    m_iEraScore = iEraScore;
}
}
