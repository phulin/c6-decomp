#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class ICore {
public:
    // XP2 declaration 0x288d2e0
    // XP2 declaration 0x288d2f0
    virtual ~ICore() = default;
    virtual bool IsKindOf(uint) const = 0;
    virtual bool IsFinalKindOf(uint) const = 0;
};

} // namespace GameCore::Interfaces
