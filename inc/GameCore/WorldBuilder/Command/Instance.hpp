#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::WorldBuilder::Command {

class Instance {
public:
    // XP2 declaration 0x2d5cd10
    Instance() = default;
    // XP2 declaration 0x2d5cd20
    // XP2 declaration 0x2d5cd30
    virtual ~Instance() = default;
    virtual uint GetType() const = 0;
    virtual const char * GetName() const = 0;
    virtual bool CanUndo() const = 0;
    virtual bool Undo() = 0;
    virtual bool CanRedo() const = 0;
    virtual bool Redo() = 0;
    // XP2 declaration 0x2d5a810
    virtual bool IsValid() const;
};

} // namespace GameCore::WorldBuilder::Command
