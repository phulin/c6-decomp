#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/Unit/BaseCommand.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Unit {

class CommandCreate : public GameCore::WorldBuilder::Unit::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 2063948460, };
protected:
    GameCore::PlotCoord m_kLocation;
public:
    // XP2 declaration 0x2d743b0
    virtual uint GetType() const;
    // XP2 declaration 0x2d73cc0
    CommandCreate(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2d73d20
    virtual const char * GetName() const;
    // XP2 declaration 0x2d73dc0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d73dd0
    virtual bool Undo();
    // XP2 declaration 0x2d73d30
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d73d40
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Unit
