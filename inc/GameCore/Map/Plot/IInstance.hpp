#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Map::Plot {

class IInstance {
public:
    // XP2 declaration 0x2a49e80
    // XP2 declaration 0x2a49e90
    virtual ~IInstance() = default;
    virtual bool IsKindOf(uint) const = 0;
    virtual bool IsFinalKindOf(uint) const = 0;
};

} // namespace GameCore::Map::Plot
