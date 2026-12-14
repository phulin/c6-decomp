#pragma once

#include "XP2/Types.hpp"
#include "GameCore/WorldBuilder/Command/Instance.hpp"
#include "GameCore/Map/Generator.hpp"

namespace GameCore::WorldBuilder::Player {

class CommandSetStartPos : public GameCore::WorldBuilder::Command::Instance {
public:
    // XP2 declaration 0x2d6da90
    CommandSetStartPos(int iPlot, const GameCore::Map::StartPosInfo & kInfo);
    // XP2 declaration 0x2d6dad0
    CommandSetStartPos(const GameCore::PlotCoord & rLoc, const GameCore::Map::StartPosInfo & kInfo);
    // XP2 declaration 0x2d6db00
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6db10
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6db30
    virtual bool Redo();
    // XP2 declaration 0x2d6dc80
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6dca0
    virtual bool Undo();
    // XP2 declaration 0x2d6e9e0
    virtual ~CommandSetStartPos();
    // XP2 declaration 0x2d6ea00
    virtual unsigned int GetType() const;
private:
    static const unsigned int COMMAND_TYPE = 601006326U;
    int m_iPlot;  // 0x8
    int m_iPrevStartPos;  // 0xc
    GameCore::Map::StartPosInfo m_StartPosInfo;  // 0x10
};

} // namespace GameCore::WorldBuilder::Player
