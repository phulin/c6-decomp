#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Interfaces {

class ICvUnknown {
public:
    // XP2 declaration 0x290bba0
    static void operator delete(void * p);
    // XP2 declaration 0x293b2f0
    static Types::GUID GetInterfaceId();
    // XP2 declaration 0x293b360
    ICvUnknown();
};

} // namespace xp2::GameCore::Interfaces
