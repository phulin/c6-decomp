#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
inline void GameCore::Cache::Game::Eras::Uninitialize() {
}
namespace GameCore::Cache::Game {
inline GameCore::EraTypes Eras::GetCurrentEra() const {
    return m_kValues.m_kVariants.m_eCurrentEra;
}
}
#ifndef _MSC_VER
namespace GameCore::Cache::Game {
inline int Eras::GetCurrentEraStartTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraStartTurn;
}
}
namespace GameCore::Cache::Game {
inline int Eras::GetCurrentEraMinimumEndTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraMinimumEndTurn;
}
}
#endif
namespace GameCore::Cache::Game {
inline int Eras::GetPlayerCurrentEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akCurrentPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerCurrentTech;
}
}
namespace GameCore::Cache::Game {
inline int Eras::GetPlayerCurrentEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akCurrentPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerCurrentCivic;
}
}
namespace GameCore::Cache::Game {
inline int Eras::GetPlayerCurrentEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akCurrentPlayerScores[index].iEraScorePerUnitPromotionEarned;
}
}
namespace GameCore::Cache::Game {
inline int Eras::GetPlayerPreviousEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerCurrentTech;
}
}
namespace GameCore::Cache::Game {
inline int Eras::GetPlayerPreviousEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerCurrentCivic;
}
}
namespace GameCore::Cache::Game {
inline int Eras::GetPlayerPreviousEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer) const {
    const auto& v = m_kValues.m_kVariants;
    const int index = static_cast<int>(ePlayer);
    if (index < 0 || index >= static_cast<int>(v.m_akPreviousPlayerScores.size())) return 0;
    return v.m_akPreviousPlayerScores[index].iEraScorePerUnitPromotionEarned;
}
}
