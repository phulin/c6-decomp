#pragma once
#include "GameCore/Analysis/Technology.hpp"
#include "GameCore/Game/Techs.hpp"
namespace GameCore::Analysis {
inline int Technology::ComputeScienceCost(const TechPath& techPath) const {
    const auto& techs = GameCore::Game::Techs::Get();
    int total = 0;
    for (auto id : techPath) total += techs.GetTechCost(id, true);
    return total;
}
}
