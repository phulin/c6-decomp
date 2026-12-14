#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Unit/BaseCommand.hpp"

namespace xp2::GameCore::WorldBuilder::Unit {

class CommandCreate : public GameCore::WorldBuilder::Unit::BaseCommand {
public:
    // XP2 declaration 0x2d73cc0
    CommandCreate(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2d73d20
    virtual const char * GetName() const;
    // XP2 declaration 0x2d73d30
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d73d40
    virtual bool Redo();
    // XP2 declaration 0x2d73dc0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d73dd0
    virtual bool Undo();
    // XP2 declaration 0x2d74390
    virtual ~CommandCreate();
    // XP2 declaration 0x2d743b0
    virtual unsigned int GetType() const;
private:
    GameCore::PlotCoord m_kLocation;  // 0x14
};

} // namespace xp2::GameCore::WorldBuilder::Unit
