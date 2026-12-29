#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x265a630
inline HeroesManager::PlayerHeroesTrackingData::PlayerHeroesTrackingData()
    : ePlayer(PlayerTypes(-1)), iNumDiscovered(0), iNumClaimed(0), iNumRecalled(0) {}

// Linux XP2 RVA 0x265a680
inline HeroesManager::HeroTrackingData::HeroTrackingData()
    : eClass(HeroClassTypes(-1)), iNumDiscoveries(0), iNumAppearances(0), eClaimPlayer(PlayerTypes(-1)) {}

// Linux XP2 RVA 0x265a670
inline HeroesManager::PlayerHeroesTrackingData::~PlayerHeroesTrackingData() {}

// Linux XP2 RVA 0x265a700
inline HeroesManager::HeroTrackingData::~HeroTrackingData() {}

} // namespace GameCore::Game
