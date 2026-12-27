#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore {

class HashID {
    enum : uint { MAX_INDEX = 2047, INVALID = static_cast<uint>(-1), };
public:
    uint ID;
    HashID();
    // XP2 declaration 0x264cca0
    HashID(uint id);
    // XP2 declaration 0x27807f0
    HashID(int id);
    // XP2 declaration 0x2d98960
    bool IsValid() const;
    // XP2 declaration 0x2817890
    void SetInvalid();
    // XP2 declaration 0x270bb90
    bool IsHash() const;
    // XP2 declaration 0x270bbb0
    bool IsIndex() const;
    // XP2 declaration 0x270bba0
    operator uint() const;
};

} // namespace GameCore
