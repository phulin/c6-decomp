#include "GameCore/Random.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Random.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d48a00
OStream& operator<<(OStream& stream, const GameCore::Random& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2d48a90
IStream& operator>>(IStream& stream, GameCore::Random& value) {
    value.Read(stream);
    return stream;
}

} // namespace Serialization
