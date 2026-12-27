#pragma once
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/History/Moment.inl"
#include "GameCore/Definition/Moment.hpp"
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
