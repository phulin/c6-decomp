#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore {

template<class T>
class Optional {
    bool m_bIsValid;
    T m_Value;
public:
    // XP2 declaration 0x2128a60
    // XP2 declaration 0x2278010
    // XP2 declaration 0x2278920
    // XP2 declaration 0x2278e90
    // XP2 declaration 0x227d0e0
    Optional();
    // XP2 declaration 0x2222690
    // XP2 declaration 0x2224a40
    // XP2 declaration 0x2239870
    // XP2 declaration 0x2d373c0
    // XP2 declaration 0x2d37460
    // XP2 declaration 0x2d37e50
    // XP2 declaration 0x2d37e90
    Optional(const T & t);
    // XP2 declaration 0x2222680
    // XP2 declaration 0x2224a30
    // XP2 declaration 0x2239860
    // XP2 declaration 0x2d37e60
    // XP2 declaration 0x2d37ea0
    Optional(const std::nullptr_t & t);
    // XP2 declaration 0x1fe6cb0
    // XP2 declaration 0x2129470
    // XP2 declaration 0x21c14c0
    // XP2 declaration 0x243d0a0
    // XP2 declaration 0x2a29e90
    // XP2 declaration 0x2a2ad60
    Optional(const Optional & other);
    // XP2 declaration 0x21297b0
    // XP2 declaration 0x2d387f0
    // XP2 declaration 0x2d38bf0
    Optional(Optional && t);
    // XP2 declaration 0x2d37350
    // XP2 declaration 0x2d51530
    void Assign(const T & t);
    // XP2 declaration 0x21297f0
    // XP2 declaration 0x221f9a0
    // XP2 declaration 0x2d38870
    // XP2 declaration 0x2d388e0
    // XP2 declaration 0x2d38c70
    void Clear();
    // XP2 declaration 0x1fe73e0
    // XP2 declaration 0x221f980
    // XP2 declaration 0x2cc3250
    Optional & operator=(const T & v);
    Optional & operator=(std::nullptr_t);
    // XP2 declaration 0x22789b0
    // XP2 declaration 0x22793a0
    // XP2 declaration 0x227d140
    // XP2 declaration 0x271b7a0
    Optional & operator=(const Optional & rhs);
    // XP2 declaration 0x2129870
    // XP2 declaration 0x2d388c0
    Optional & operator=(Optional && other);
    // XP2 declaration 0x231abf0
    // XP2 declaration 0x29d3f90
    // XP2 declaration 0x2a3e360
    operator bool() const;
    // XP2 declaration 0x26f91c0
    bool operator!() const;
    // XP2 declaration 0x1fe7280
    // XP2 declaration 0x1fe73b0
    // XP2 declaration 0x2a25d00
    // XP2 declaration 0x2a25d10
    // XP2 declaration 0x2a25de0
    const T & Get() const;
    // XP2 declaration 0x1fe27c0
    // XP2 declaration 0x21c1440
    // XP2 declaration 0x242d360
    // XP2 declaration 0x2cc3240
    // XP2 declaration 0x2cc3270
    // XP2 declaration 0x2d37e40
    // XP2 declaration 0x2d37e80
    T & Get();
    // XP2 declaration 0x1fe27a0
    // XP2 declaration 0x1fe7270
    // XP2 declaration 0x1fe7380
    // XP2 declaration 0x21c1430
    // XP2 declaration 0x242d350
    // XP2 declaration 0x2a25cf0
    // XP2 declaration 0x2a25dd0
    // XP2 declaration 0x2cc3230
    // XP2 declaration 0x2cc3260
    bool IsValid() const;
};

} // namespace GameCore
