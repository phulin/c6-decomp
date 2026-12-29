#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
namespace GameCore::Analysis {
inline int Civic::ComputeCultureCost(const CivicPath& civicPath) const {
    const auto& culture = GameCore::Game::Culture::Get();
    int total = 0;
    for (auto id : civicPath) total += culture.GetCivicCost(id, true);
    return total;
}
}
