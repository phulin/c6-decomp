#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::WorldBuilder::Command {

enum ApplyTypes { UNDO = 0, REDO = 1, };

enum IResultCode { SUCCESS = 0, UNKNOWN_FAILURE = -1684396684, INVALID_LOCATION = 658692363, };

} // namespace GameCore::WorldBuilder::Command

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::WorldBuilder::Command {

class Instance {
public:
    // XP2 declaration 0x2d5cd10
    Instance();
    // XP2 declaration 0x2d5cd20
    // XP2 declaration 0x2d5cd30
    virtual ~Instance();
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

namespace GameCore::WorldBuilder::Command { class Instance; }

namespace GameCore::WorldBuilder::Command {

using InstancePtr = std::shared_ptr<GameCore::WorldBuilder::Command::Instance>;

} // namespace GameCore::WorldBuilder::Command

namespace GameCore::WorldBuilder::Command { class Instance; }

namespace GameCore::WorldBuilder::Command {

using InstanceList = eastl::list<std::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>;

} // namespace GameCore::WorldBuilder::Command

// Linux XP2 RVA 0x2d5a810
inline bool GameCore::WorldBuilder::Command::Instance::IsValid() const {
    return true;
}
