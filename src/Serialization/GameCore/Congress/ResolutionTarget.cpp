#include "GameCore/Congress/ResolutionTarget.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Congress/ResolutionTarget.cpp.h"

namespace Serialization {



// Linux XP2 RVA 0x2c564f0
IStream& operator>>(IStream& stream, GameCore::Congress::ResolutionTarget& value) {
    int version;
    stream >> version;
    return value.Read(stream);
}

} // namespace Serialization
