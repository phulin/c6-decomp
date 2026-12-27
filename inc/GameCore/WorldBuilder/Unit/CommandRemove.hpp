#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "GameCore/WorldBuilder/Command/InstanceList.hpp"
#include "GameCore/WorldBuilder/Unit/BaseCommand.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Unit {

class CommandRemove : public GameCore::WorldBuilder::Unit::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-1672239257), };
protected:
    GameCore::WorldBuilder::Command::InstanceList m_kCommandList;
public:
    // XP2 declaration 0x2d74410
    virtual uint GetType() const;
    // XP2 declaration 0x2d73e00
    CommandRemove(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2d73ef0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d73f40
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d73f50
    virtual bool Undo();
    // XP2 declaration 0x2d73f00
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d73f10
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Unit
