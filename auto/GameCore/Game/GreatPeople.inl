#pragma once
#include "GameCore/Game/GreatPeople.hpp"
namespace GameCore::Game {
inline void GreatPeople::UnsubscribeFromSignals() {
    m_onGreatPersonPointsChanged.Unsubscribe();
    m_onGameEraChanged.Unsubscribe();
    m_onPlayerChangeEra.Unsubscribe();
}
}
