#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Command {

class Instance {
public:
    // XP2 declaration 0x2d5a810
    virtual bool IsValid() const;
    // XP2 declaration 0x2d5cd10
    Instance();
    // XP2 declaration 0x2d5cd20
    // XP2 declaration 0x2d5cd30
    virtual ~Instance();
};

} // namespace xp2::GameCore::WorldBuilder::Command
