#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }

#include "GameCore/ResourceTypes.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Map {

class CommandSetResource : public GameCore::WorldBuilder::Map::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 783999604, };
protected:
    GameCore::ResourceTypes m_eResourceType;
    int m_iAmount;
public:
    // XP2 declaration 0x2d62240
    virtual uint GetType() const;
    // XP2 declaration 0x2d5f290
    CommandSetResource(GameCore::ResourceTypes eResourceType, int iAmount, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5f2d0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5f300
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5f310
    virtual bool Undo();
    // XP2 declaration 0x2d5f2e0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5f2f0
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Map
