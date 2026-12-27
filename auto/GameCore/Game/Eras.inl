#pragma once
#include "GameCore/Game/Eras.hpp"
#include "FAutoVariableAccess.inl"
namespace GameCore::Game {
inline int Eras::GetThresholdShiftFromGovernment(GameCore::GovernmentTypes) { return 0; }
}
namespace GameCore::Game {
inline int Eras::GetPlayerEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCurrentTech;
}
}
namespace GameCore::Game {
inline int Eras::GetPlayerEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCurrentCivic;
}
}
