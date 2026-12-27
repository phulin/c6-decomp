#pragma once
#include "GameCore/AI/EspionageManager.hpp"
namespace GameCore::AI {
inline void EspionageManager::OnPlayerIntroduced(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != static_cast<PlayerTypes>(-1)) AddEspionageAi(ePlayer);
}
}
