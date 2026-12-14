#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Command/Instance.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

class BaseCommand : public GameCore::WorldBuilder::Command::Instance {
protected:
    BaseCommand() = default;
public:
    // XP2 declaration 0x2d5eb00
    // DWARF: BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, int iPlotIndex);
    BaseCommand(xp2::Type<"GameCore::WorldBuilder::Map::BaseCommand::Type"> eType, int iPlotIndex);
    // XP2 declaration 0x2d5eb30
    // DWARF: BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, const GameCore::PlotCoord & kLocation);
    BaseCommand(xp2::Type<"GameCore::WorldBuilder::Map::BaseCommand::Type"> eType, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d5eb60
    // DWARF: BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, GameCore::Map::Plot::Instance * pkPlot);
    BaseCommand(xp2::Type<"GameCore::WorldBuilder::Map::BaseCommand::Type"> eType, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5eb90
    GameCore::Map::Plot::Instance * GetPlot();
    // XP2 declaration 0x2d5ebb0
    const GameCore::Map::Plot::Instance * GetPlot() const;
    // XP2 declaration 0x2d5ebd0
    bool IsValidPlot() const;
    // XP2 declaration 0x2d62310
    virtual ~BaseCommand();
private:
    xp2::Type<"GameCore::WorldBuilder::Map::BaseCommand::Type"> m_eCommandType;  // 0x8
    int m_iPlotIndex;  // 0xc
};

} // namespace xp2::GameCore::WorldBuilder::Map
