#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/WorldBuilder/Command/Instance.hpp"

namespace GameCore::WorldBuilder::Map {

class BaseCommand : public GameCore::WorldBuilder::Command::Instance {
    enum Type { CHANGE_TERRAIN = 0, CHANGE_IMPROVEMENT = 1, CHANGE_FEATURE = 2, CHANGE_RESOURCE = 3, CHANGE_ROUTE = 4, CHANGE_RIVER = 5, CHANGE_CLIFF = 6, CHANGE_REVEALED = 7, };
protected:
    GameCore::WorldBuilder::Map::BaseCommand::Type m_eCommandType;
    int m_iPlotIndex;
public:
    // XP2 declaration 0x2d5eb00
    BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, int iPlotIndex);
    // XP2 declaration 0x2d5eb30
    BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d5eb60
    BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5eb90
    GameCore::Map::Plot::Instance * GetPlot();
    // XP2 declaration 0x2d5ebb0
    const GameCore::Map::Plot::Instance * GetPlot() const;
    // XP2 declaration 0x2d5ebd0
    bool IsValidPlot() const;
};

} // namespace GameCore::WorldBuilder::Map
