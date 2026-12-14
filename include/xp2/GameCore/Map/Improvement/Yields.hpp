#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Improvement {

class Yields {
public:
    class YieldContributions;
    // XP2 declaration 0x2a3e910
    int GetYieldFrom(GameCore::DistrictTypes district, GameCore::YieldTypes yield, int x, int y, const GameCore::AI::AiMapChanges * changes) const;
    // XP2 declaration 0x2a3ed30
    int GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, int x, int y) const;
    // XP2 declaration 0x2a3edf0
    int GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, const GameCore::PlotCoord & loc) const;
    // XP2 declaration 0x2a40190
    GameCore::AdjacencyBonusTypes GetAdjacencyBonusType(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot, GameCore::DirectionTypes eDirection, int & iSubType) const;
    // XP2 declaration 0x2a409a0
    String::Basic GetAdjacencyBonusTooltip(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes eYield) const;
};

class Yields::YieldContributions {
public:
    // XP2 declaration 0x2a412e0
    YieldContributions();
    // XP2 declaration 0x2a412f0
    ~YieldContributions();
    // XP2 declaration 0x2a41530
    YieldContributions(Yields::YieldContributions &&);
private:
    unsigned int uiAdjacencyYieldChangeType;  // 0x0
    xp2::Type<"GameCore::Map::Improvement::Yields::PlotIndexArray"> kPlots;  // 0x8
};

} // namespace xp2::GameCore::Map::Improvement
