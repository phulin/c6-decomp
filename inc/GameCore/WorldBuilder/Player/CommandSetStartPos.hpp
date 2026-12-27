#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/Map/StartPosInfo.hpp"
#include "GameCore/WorldBuilder/Command/Instance.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Player {

class CommandSetStartPos : public GameCore::WorldBuilder::Command::Instance {
public:
    static const uint COMMAND_TYPE = 601006326;
private:
    int m_iPlot;
    int m_iPrevStartPos;
    GameCore::Map::StartPosInfo m_StartPosInfo;
public:
    // XP2 declaration 0x2d6da90
    CommandSetStartPos(int iPlot, const GameCore::Map::StartPosInfo & kInfo);
    // XP2 declaration 0x2d6dad0
    CommandSetStartPos(const GameCore::PlotCoord & rLoc, const GameCore::Map::StartPosInfo & kInfo);
    // XP2 declaration 0x2d6ea00
    virtual uint GetType() const;
    // XP2 declaration 0x2d6db00
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6dc80
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6dca0
    virtual bool Undo();
    // XP2 declaration 0x2d6db10
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6db30
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Player
