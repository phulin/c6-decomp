#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
namespace GameCore::Analysis {
inline int Technology::ComputeScienceCost(const TechPath& techPath) const {
    const auto& techs = GameCore::Game::Techs::Get();
    int total = 0;
    for (auto id : techPath) total += techs.GetTechCost(id, true);
    return total;
}
}
