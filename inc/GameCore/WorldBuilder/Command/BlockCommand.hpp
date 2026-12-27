#pragma once

#include "Libraries.hpp"

#include "GameCore/WorldBuilder/Command/Instance.hpp"
#include "GameCore/WorldBuilder/Command/InstanceList.hpp"
#include "GameCore/WorldBuilder/Command/InstancePtr.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Command {

class BlockCommand : public GameCore::WorldBuilder::Command::Instance {
    enum class CommandType : uint { COMMAND_TYPE = 371476039, };
protected:
    GameCore::WorldBuilder::Command::InstanceList m_kChildInstances;
    bool m_bIsClosed;
    bool m_bCanUndo;
public:
    // XP2 declaration 0x2d5d6f0
    virtual uint GetType() const;
    // XP2 declaration 0x2d5cd40
    BlockCommand();
    // XP2 declaration 0x2d5cd70
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5cd80
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5cd90
    virtual bool Undo();
    // XP2 declaration 0x2d5ce30
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5ced0
    virtual bool Redo();
    // XP2 declaration 0x2d5d600
    bool IsClosed() const;
    // XP2 declaration 0x2d5cf70
    void SetClosed(bool bState);
    // XP2 declaration 0x2d5cf80
    void Add(GameCore::WorldBuilder::Command::InstancePtr pkInstance);
};

} // namespace GameCore::WorldBuilder::Command
