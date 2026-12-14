#pragma once

#include "XP2/Types.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"

namespace GameCore::WorldBuilder::Map {

class CommandSetRoute : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    // XP2 declaration 0x2d5f380
    CommandSetRoute(GameCore::RouteTypes eRoute, bool bPillaged, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5f3c0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5f3d0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5f3e0
    virtual bool Redo();
    // XP2 declaration 0x2d5f460
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5f470
    virtual bool Undo();
    // XP2 declaration 0x2d62250
    virtual ~CommandSetRoute();
    // XP2 declaration 0x2d62270
    virtual unsigned int GetType() const;
private:
    static const unsigned int COMMAND_TYPE = 1116121799U;
    GameCore::RouteTypes m_eRouteType;  // 0x10
    bool m_bPillaged;  // 0x14
};

} // namespace GameCore::WorldBuilder::Map
