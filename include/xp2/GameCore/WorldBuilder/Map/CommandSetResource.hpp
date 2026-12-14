#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Map/BaseCommand.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

class CommandSetResource : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    // XP2 declaration 0x2d5f290
    CommandSetResource(GameCore::ResourceTypes eResourceType, int iAmount, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5f2d0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5f2e0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5f2f0
    virtual bool Redo();
    // XP2 declaration 0x2d5f300
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5f310
    virtual bool Undo();
    // XP2 declaration 0x2d62220
    virtual ~CommandSetResource();
    // XP2 declaration 0x2d62240
    virtual unsigned int GetType() const;
private:
    GameCore::ResourceTypes m_eResourceType;  // 0x10
    int m_iAmount;  // 0x14
};

} // namespace xp2::GameCore::WorldBuilder::Map
