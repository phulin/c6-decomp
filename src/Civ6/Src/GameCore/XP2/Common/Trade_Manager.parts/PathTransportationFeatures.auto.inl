#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
namespace GameCore::Trade {
inline int PathTransportationFeatures::CalculateTransportationEfficiencyScore() const {
    if (!Context::Globals::GetParameters()) return 0;
    int score = multipleDomainFeatures * Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_MULTIPLE_DOMAINS();
    score += portalUses * Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_PORTAL_USE();
    score += bestRouteTiles * Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_BEST_ROUTE_TILE();
    score += waterTiles * Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_WATER_TILE();
    return score;
}
}
