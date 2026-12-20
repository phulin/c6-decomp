#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Map::Plot {

class IInstance {
public:
    // XP2 declaration 0x2a49e70
    IInstance(const IInstance&);
    // XP2 declaration 0x2a49e80
    // XP2 declaration 0x2a49e90
    virtual ~IInstance();
    // XP2 declaration 0x2a4a070
    IInstance& operator=(const IInstance&);
    // XP2 declaration 0x2bcaaf0
    IInstance();
    virtual bool IsKindOf(unsigned int type) const = 0;
    virtual bool IsFinalKindOf(unsigned int type) const = 0;
};

} // namespace GameCore::Map::Plot
