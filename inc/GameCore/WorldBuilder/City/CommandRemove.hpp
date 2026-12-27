#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }

#include "GameCore/WorldBuilder/City/BaseCommand.hpp"
#include "GameCore/WorldBuilder/Command/InstanceList.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::City {

class CommandRemove : public GameCore::WorldBuilder::City::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-564532097), };
protected:
    GameCore::WorldBuilder::Command::InstanceList m_kCommandList;
public:
    // XP2 declaration 0x2d5a870
    virtual uint GetType() const;
    // XP2 declaration 0x2d58920
    CommandRemove(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2d58a10
    virtual const char * GetName() const;
    // XP2 declaration 0x2d58a50
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d58a60
    virtual bool Undo();
    // XP2 declaration 0x2d58a20
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d58a30
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::City
