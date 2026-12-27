#pragma once

#include "Libraries.hpp"

#include "Platform/StaticHeapAllocator.hpp"
#include "Types/LinearAlloc/DefaultInlineStatic.hpp"

namespace Types::LinearAlloc {

template<class T, unsigned int BUFFER_ELEMENTS, unsigned int ePool, unsigned int nTag>
struct DefaultInline : public ::Types::LinearAlloc::DefaultInlineStatic<T, BUFFER_ELEMENTS, ::Platform::StaticHeapAllocator<ePool, nTag> > {
    // XP2 declaration 0x1ffa650
    // XP2 declaration 0x1ffb190
    // XP2 declaration 0x2053740
    // XP2 declaration 0x20743e0
    // XP2 declaration 0x20943b0
    // XP2 declaration 0x209aaf0
    // XP2 declaration 0x20ad2d0
    // XP2 declaration 0x20e25a0
    // XP2 declaration 0x2140490
    // XP2 declaration 0x2155090
    // XP2 declaration 0x2158230
    // XP2 declaration 0x2182460
    // XP2 declaration 0x2190d70
    // XP2 declaration 0x21e0220
    // XP2 declaration 0x21e61c0
    // XP2 declaration 0x243bed0
    // XP2 declaration 0x263eba0
    // XP2 declaration 0x26ab840
    // XP2 declaration 0x27033c0
    // XP2 declaration 0x2704b90
    // XP2 declaration 0x2709070
    // XP2 declaration 0x270bc30
    // XP2 declaration 0x27b04d0
    // XP2 declaration 0x27b42c0
    // XP2 declaration 0x27b5e20
    // XP2 declaration 0x27f4690
    // XP2 declaration 0x27f53b0
    // XP2 declaration 0x281e830
    // XP2 declaration 0x283e1e0
    // XP2 declaration 0x28711d0
    // XP2 declaration 0x28bd080
    // XP2 declaration 0x28e1c50
    // XP2 declaration 0x28e1f10
    // XP2 declaration 0x2944b20
    // XP2 declaration 0x2944ca0
    // XP2 declaration 0x294d4f0
    // XP2 declaration 0x29764e0
    // XP2 declaration 0x297f0b0
    // XP2 declaration 0x297f730
    // XP2 declaration 0x2980140
    // XP2 declaration 0x29d9660
    // XP2 declaration 0x29de0d0
    // XP2 declaration 0x29fe720
    // XP2 declaration 0x29fefc0
    // XP2 declaration 0x2a044b0
    // XP2 declaration 0x2a0da80
    // XP2 declaration 0x2a31210
    // XP2 declaration 0x2a64f50
    // XP2 declaration 0x2ac4dd0
    // XP2 declaration 0x2ac6030
    // XP2 declaration 0x2b08bc0
    // XP2 declaration 0x2b55b80
    // XP2 declaration 0x2bb93a0
    // XP2 declaration 0x2bbfa70
    // XP2 declaration 0x2c025e0
    // XP2 declaration 0x2c54670
    // XP2 declaration 0x2c54fd0
    // XP2 declaration 0x2c97370
    // XP2 declaration 0x2d03aa0
    // XP2 declaration 0x2d03ac0
    // XP2 declaration 0x2d33de0
    // XP2 declaration 0x2d85400
    // XP2 declaration 0x2d9b080
    // XP2 declaration 0x2da6c00
    // XP2 declaration 0x2de3810
    // XP2 declaration 0x2decf70
    // XP2 declaration 0x2df8cc0
    // XP2 declaration 0x2df90a0
    // XP2 declaration 0x2df9480
    // XP2 declaration 0x2df9860
    // XP2 declaration 0x2df9c40
    DefaultInline();
};

} // namespace Types::LinearAlloc
