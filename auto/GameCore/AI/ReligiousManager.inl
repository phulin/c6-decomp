#pragma once
#include "GameCore/AI/ReligiousManager.hpp"
namespace GameCore::AI {
inline void ReligiousManager::OnPlayerIntroduced(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != static_cast<PlayerTypes>(-1)) AddReligiousAi(ePlayer);
}
}
