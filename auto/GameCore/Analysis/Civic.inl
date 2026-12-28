#pragma once
#include "GameCore/Analysis/Civic.hpp"
#include "GameCore/Game/Culture.hpp"
namespace GameCore::Analysis {
inline int Civic::ComputeCultureCost(const CivicPath& civicPath) const {
    const auto& culture = GameCore::Game::Culture::Get();
    int total = 0;
    for (auto id : civicPath) total += culture.GetCivicCost(id, true);
    return total;
}
}
