#pragma once

#include "XP2/Types.hpp"

namespace GameCore::WorldBuilder::Command {

class Instance {
public:
    // Linux XP2 RVA 0x2d5cd10
    Instance() = default;
    // Linux XP2 RVA 0x2d5cd20
    // Linux XP2 RVA 0x2d5cd30
    virtual ~Instance() = default;
    virtual unsigned int GetType() const = 0;
    virtual bool IsValid() const;
};

} // namespace GameCore::WorldBuilder::Command
