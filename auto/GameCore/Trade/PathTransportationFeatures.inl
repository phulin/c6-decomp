#pragma once
#include "GameCore/Trade/PathTransportationFeatures.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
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
