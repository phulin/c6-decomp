#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Map/BaseCommand.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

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
    xp2::Type<"const uint"> COMMAND_TYPE;
    GameCore::RouteTypes m_eRouteType;  // 0x10
    bool m_bPillaged;  // 0x14
};

} // namespace xp2::GameCore::WorldBuilder::Map
