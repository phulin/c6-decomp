#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Improvement {

class Yields {
    struct YieldContributions;
    using PlotIndexArray = std::vector<int, std::allocator<int> >;
public:
    using YieldContributionsList = std::list<GameCore::Map::Improvement::Yields::YieldContributions, std::allocator<GameCore::Map::Improvement::Yields::YieldContributions> >;
private:
    struct YieldContributions {
        uint uiAdjacencyYieldChangeType;
        GameCore::Map::Improvement::Yields::PlotIndexArray kPlots;
    };
public:
    // XP2 declaration 0x2a3e910
    int GetYieldFrom(GameCore::DistrictTypes district, GameCore::YieldTypes yield, int x, int y, const GameCore::AI::AiMapChanges * changes) const;
    // XP2 declaration 0x2a3ea20
    int GetYieldFrom(GameCore::DistrictTypes district, GameCore::YieldTypes yield, const GameCore::PlotCoord & loc, const GameCore::AI::AiMapChanges * changes) const;
    // XP2 declaration 0x2a3e980
    int GetYieldFrom(GameCore::DistrictTypes district, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, const GameCore::AI::AiMapChanges * changes) const;
    // XP2 declaration 0x2a3ed30
    int GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, int x, int y) const;
    // XP2 declaration 0x2a3edf0
    int GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, const GameCore::PlotCoord & loc) const;
    // XP2 declaration 0x2a3ed90
    int GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, GameCore::Map::Improvement::Yields::YieldContributionsList * pkContributions) const;
    // XP2 declaration 0x2a3ea80
    int GetPlayerYieldFrom(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes district, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, const GameCore::AI::AiMapChanges * changes) const;
    // XP2 declaration 0x2a3ee50
    int GetPlayerYieldFrom(GameCore::PlayerTypes ePlayer, GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, GameCore::Map::Improvement::Yields::YieldContributionsList * pkYieldContributions) const;
    // XP2 declaration 0x2a3f150
    int GetPlayerYieldFrom(GameCore::PlayerTypes ePlayer, const GameCore::Definition::Adjacency_YieldChangeReference yieldChange, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, const GameCore::AI::AiMapChanges * changes, GameCore::Map::Improvement::Yields::PlotIndexArray * pkPlotArray) const;
    // XP2 declaration 0x2a40190
    GameCore::AdjacencyBonusTypes GetAdjacencyBonusType(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot, GameCore::DirectionTypes eDirection, int & iSubType) const;
    // XP2 declaration 0x2a409a0
    ::String::Basic GetAdjacencyBonusTooltip(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2a3fc60
    GameCore::FixedPoint GetPlayerBonusYieldFromModifiers(GameCore::ImprovementTypes eImprovement, const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2a3fd30
    GameCore::FixedPoint GetPlayerBonusTechYieldFrom(GameCore::PlayerTypes ePlayer, GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2a3fe40
    GameCore::FixedPoint GetPlayerBonusCivicYieldFrom(GameCore::PlayerTypes ePlayer, GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield) const;
private:
    // XP2 declaration 0x2a3fa50
    int GetYieldFrom(GameCore::FeatureTypes eFeature, int iAmount, const GameCore::Map::Plot::Instance * plot) const;
    // XP2 declaration 0x2a3f9c0
    int GetYieldFrom(GameCore::TerrainTypes eTerrain, int iAmount, const GameCore::Map::Plot::Instance * plot) const;
    // XP2 declaration 0x2a3fae0
    int GetYieldFrom(GameCore::ImprovementTypes eImprovement, int iAmount, const GameCore::Map::Plot::Instance * plot) const;
    // XP2 declaration 0x2a3fb70
    int GetYieldFromAdjacentDistrict(int iAmount, const GameCore::Map::Plot::Instance * plot, const GameCore::AI::AiMapChanges * changes) const;
    // XP2 declaration 0x2a3ff50
    bool IsBonusValid(GameCore::PlayerTypes ePlayer, const GameCore::Definition::Adjacency_YieldChangeReference yieldChange) const;
};

} // namespace GameCore::Map::Improvement
