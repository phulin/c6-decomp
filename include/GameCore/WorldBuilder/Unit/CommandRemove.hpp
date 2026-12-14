#pragma once

#include "XP2/Types.hpp"
#include "GameCore/WorldBuilder/Unit/BaseCommand.hpp"

#include <EASTL/list.h>

namespace GameCore::WorldBuilder::Unit {

class CommandRemove : public GameCore::WorldBuilder::Unit::BaseCommand {
public:
    // XP2 declaration 0x2d73e00
    CommandRemove(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2d73ef0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d73f00
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d73f10
    virtual bool Redo();
    // XP2 declaration 0x2d73f40
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d73f50
    virtual bool Undo();
    // XP2 declaration 0x2d743c0
    // XP2 declaration 0x2d743f0
    virtual ~CommandRemove();
    // XP2 declaration 0x2d74410
    virtual unsigned int GetType() const;
private:
    GameCore::WorldBuilder::Command::InstanceList m_kCommandList;  // 0x18
};

} // namespace GameCore::WorldBuilder::Unit
