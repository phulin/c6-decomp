#pragma once

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"

namespace Serialization {

// Linux XP2 RVA 0x2a7e160
template<class T>
bool WriteArray(OStream& stream, const T* values, size_t count) {
    stream << static_cast<uint>(count);
    for (uint i = 0; i < count; ++i) stream << values[i];
    return true;
}

// Linux XP2 RVA 0x2a7ea50
// Linux XP2 RVA 0x2ba94a0
template<class T>
int ReadArray(IStream& stream, T* values, size_t capacity) {
    uint count;
    stream >> count;
    if (count != 0) {
        for (uint i = 0; i < count; ++i) {
            if (i < capacity) {
                stream >> values[i];
            } else {
                T discarded;
                stream >> discarded;
            }
        }
    }
    return static_cast<int>(count);
}

} // namespace Serialization
