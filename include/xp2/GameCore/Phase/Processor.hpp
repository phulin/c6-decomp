#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Phase {

class Processor {
public:
    // XP2 declaration 0x2a54850
    static void Uninitialize();
    // XP2 declaration 0x2a55340
    static const char * GetPhaseSound();
    // XP2 declaration 0x2a553d0
    static const char * GetCurrentTurnSegmentName();
};

} // namespace xp2::GameCore::Phase
