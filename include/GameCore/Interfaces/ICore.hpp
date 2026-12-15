#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Interfaces {

class ICore {
public:
    ICore();
    virtual ~ICore() = 0;
    virtual bool IsKindOf(unsigned int uiType) const = 0;
    virtual bool IsFinalKindOf(unsigned int uiType) const = 0;
};

} // namespace GameCore::Interfaces
