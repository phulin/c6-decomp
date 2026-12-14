#pragma once

#include "XP2/Types.hpp"
#include "GameCore/WorldBuilder/Command/Instance.hpp"

namespace GameCore::WorldBuilder::Map {

class BaseCommand : public GameCore::WorldBuilder::Command::Instance {
public:
    enum Type {
        CHANGE_TERRAIN = 0, CHANGE_IMPROVEMENT = 1, CHANGE_FEATURE = 2, CHANGE_RESOURCE = 3,
        CHANGE_ROUTE = 4, CHANGE_RIVER = 5, CHANGE_CLIFF = 6, CHANGE_REVEALED = 7,
    };

protected:
    BaseCommand() = default;
public:
    // XP2 declaration 0x2d5eb00
    // DWARF: BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, int iPlotIndex);
    BaseCommand(Type eType, int iPlotIndex);
    // XP2 declaration 0x2d5eb30
    // DWARF: BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, const GameCore::PlotCoord & kLocation);
    BaseCommand(Type eType, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d5eb60
    // DWARF: BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, GameCore::Map::Plot::Instance * pkPlot);
    BaseCommand(Type eType, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5eb90
    GameCore::Map::Plot::Instance * GetPlot();
    // XP2 declaration 0x2d5ebb0
    const GameCore::Map::Plot::Instance * GetPlot() const;
    // XP2 declaration 0x2d5ebd0
    bool IsValidPlot() const;
    // XP2 declaration 0x2d62310
    virtual ~BaseCommand();
private:
    Type m_eCommandType;  // 0x8
    int m_iPlotIndex;  // 0xc
};

} // namespace GameCore::WorldBuilder::Map
