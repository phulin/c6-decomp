#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }

#include "GameCore/RouteTypes.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Map {

class CommandSetRoute : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    static const uint COMMAND_TYPE = 1116121799;
protected:
    GameCore::RouteTypes m_eRouteType;
    bool m_bPillaged;
public:
    // XP2 declaration 0x2d5f380
    CommandSetRoute(GameCore::RouteTypes eRoute, bool bPillaged, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d62270
    virtual uint GetType() const;
    // XP2 declaration 0x2d5f3c0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5f460
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5f470
    virtual bool Undo();
    // XP2 declaration 0x2d5f3d0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5f3e0
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Map
