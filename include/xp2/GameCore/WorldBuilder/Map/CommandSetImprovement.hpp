#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Map/BaseCommand.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

class CommandSetImprovement : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    // XP2 declaration 0x2d5f1a0
    CommandSetImprovement(GameCore::ImprovementTypes eImprovementType, GameCore::PlayerTypes eOwner, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5f1e0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5f1f0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5f200
    virtual bool Redo();
    // XP2 declaration 0x2d5f210
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5f220
    virtual bool Undo();
    // XP2 declaration 0x2d621f0
    virtual ~CommandSetImprovement();
    // XP2 declaration 0x2d62210
    virtual unsigned int GetType() const;
private:
    GameCore::ImprovementTypes m_eImprovementType;  // 0x10
    GameCore::PlayerTypes m_eOwner;  // 0x14
};

} // namespace xp2::GameCore::WorldBuilder::Map
