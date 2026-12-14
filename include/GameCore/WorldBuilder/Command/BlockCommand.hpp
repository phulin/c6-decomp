#pragma once

#include "XP2/Types.hpp"
#include "GameCore/WorldBuilder/Command/Instance.hpp"

#include <EASTL/list.h>

namespace GameCore::WorldBuilder::Command {

class BlockCommand : public GameCore::WorldBuilder::Command::Instance {
public:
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
    // XP2 declaration 0x2d5cf70
    void SetClosed(bool bState);
    // XP2 declaration 0x2d5cf80
    void Add(GameCore::WorldBuilder::Command::InstancePtr pkInstance);
    // XP2 declaration 0x2d5d600
    bool IsClosed() const;
    // XP2 declaration 0x2d5d6b0
    // XP2 declaration 0x2d5d6d0
    virtual ~BlockCommand();
    // XP2 declaration 0x2d5d6f0
    virtual unsigned int GetType() const;
private:
    GameCore::WorldBuilder::Command::InstanceList m_kChildInstances;  // 0x8
    bool m_bIsClosed;  // 0x20
    bool m_bCanUndo;  // 0x21
};

} // namespace GameCore::WorldBuilder::Command
