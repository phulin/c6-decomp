#pragma once

#include "XP2/Types.hpp"
#include "GameCore/WorldBuilder/City/BaseCommand.hpp"

#include <EASTL/list.h>

namespace GameCore::WorldBuilder::City {

class CommandRemove : public GameCore::WorldBuilder::City::BaseCommand {
public:
    // XP2 declaration 0x2d58920
    CommandRemove(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2d58a10
    virtual const char * GetName() const;
    // XP2 declaration 0x2d58a20
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d58a30
    virtual bool Redo();
    // XP2 declaration 0x2d58a50
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d58a60
    virtual bool Undo();
    // XP2 declaration 0x2d5a820
    // XP2 declaration 0x2d5a850
    virtual ~CommandRemove();
    // XP2 declaration 0x2d5a870
    virtual unsigned int GetType() const;
private:
    GameCore::WorldBuilder::Command::InstanceList m_kCommandList;  // 0x10
};

} // namespace GameCore::WorldBuilder::City
