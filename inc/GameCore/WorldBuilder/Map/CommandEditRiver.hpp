#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/DirectionTypes.hpp"
#include "GameCore/FlowDirectionTypes.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"
#include "GameCore/WorldBuilder/Map/EdgeIndices.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Map {

class CommandEditRiver : public GameCore::WorldBuilder::Map::BaseCommand {
    enum ResultCode { JOINING_RIVERS = 2055488792, NOT_NEAR_RIVER_OR_WATER = 1411502760, SPLITTING_RIVER = -1805561157, };
public:
    static const uint COMMAND_TYPE = 699158666;
private:
    GameCore::DirectionTypes m_eSide;
    bool m_bAdd;
public:
    // XP2 declaration 0x2d5f480
    CommandEditRiver(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d622a0
    virtual uint GetType() const;
    // XP2 declaration 0x2d5f4c0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5fc50
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5fc60
    virtual bool Undo();
    // XP2 declaration 0x2d5f4d0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5f4e0
    virtual bool Redo();
    // XP2 declaration 0x2d5f7e0
    static GameCore::WorldBuilder::Map::CommandEditRiver::ResultCode CanAddRiver(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eSide, GameCore::WorldBuilder::Map::EdgeIndices * paNeighboringEdges);
    // XP2 declaration 0x2d5fa90
    static GameCore::WorldBuilder::Map::CommandEditRiver::ResultCode CanRemoveRiver(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eSide);
private:
    // XP2 declaration 0x2d5fad0
    GameCore::FlowDirectionTypes GetFlowDirection() const;
};

} // namespace GameCore::WorldBuilder::Map
